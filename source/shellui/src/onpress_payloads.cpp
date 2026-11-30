/* Copyright (C) 2025 BombaHen / LightningMods — OnPress payloads / auto-start */
#include "onpress.hpp"
#include "shellui_payload_state.hpp"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <fcntl.h>
#include <pthread.h>
#include <strings.h>
#include <string>
#include <sys/stat.h>
#include <unistd.h>

void *load_payload_thread(void *args);

namespace {

/*
 * Destination for user-supplied XML patch files. "Load XML patches" on the
 * Payloads page copies any *.xml it can find on the console or an attached
 * USB drive here; nothing else in BombaHen reads this directory yet, so this
 * is purely a staging location the user (or a future patch loader) can rely
 * on existing.
 */
constexpr const char *kXmlPatchesDestDir = "/data/BombaHen/patches/xml";

bool ensure_dir(const char *path) {
  return mkdir(path, 0777) == 0 || errno == EEXIST;
}

bool ensure_xml_patches_dir() {
  ensure_dir("/data/BombaHen");
  ensure_dir("/data/BombaHen/patches");
  return ensure_dir(kXmlPatchesDestDir);
}

bool has_xml_extension(const char *name) {
  const size_t len = strlen(name);
  return len > 4 && strcasecmp(name + (len - 4), ".xml") == 0;
}

bool copy_xml_file(const char *source, const char *destination) {
  FILE *src = fopen(source, "rb");
  if (!src)
    return false;
  FILE *dest = fopen(destination, "wb");
  if (!dest) {
    fclose(src);
    return false;
  }
  char buffer[4096];
  size_t bytes;
  bool ok = true;
  while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0) {
    if (fwrite(buffer, 1, bytes, dest) != bytes) {
      ok = false;
      break;
    }
  }
  fclose(src);
  fclose(dest);
  return ok;
}

/** Copy every *.xml directly inside source_dir into kXmlPatchesDestDir. */
int copy_xml_patches_from(const char *source_dir) {
  if (strcmp(source_dir, kXmlPatchesDestDir) == 0)
    return 0; // never copy the destination onto itself
  DIR *dir = opendir(source_dir);
  if (!dir)
    return 0;

  int copied = 0;
  char src_path[1024];
  char dest_path[1024];
  while (struct dirent *entry = readdir(dir)) {
    if (!has_xml_extension(entry->d_name))
      continue;
    snprintf(src_path, sizeof(src_path), "%s/%s", source_dir, entry->d_name);
    snprintf(dest_path, sizeof(dest_path), "%s/%s", kXmlPatchesDestDir,
             entry->d_name);
    if (copy_xml_file(src_path, dest_path))
      ++copied;
  }
  closedir(dir);
  return copied;
}

constexpr const char *kRunPrefix = "id_payload_run_";
constexpr const char *kAutoStartPrefix = "id_payload_autostart_";
constexpr const char *kPriorityPrefix = "id_payload_priority_";
constexpr const char *kDelayPrefix = "id_payload_delay_";

PayloadEntry *payload_for_control(const std::string &control_id,
                                  const char *prefix) {
  const std::string prefix_string(prefix);
  if (control_id.rfind(prefix_string, 0) != 0)
    return nullptr;
  const std::string id = control_id.substr(prefix_string.size());
  for (auto &entry : g_ui.payloads_list)
    if (entry.id == id)
      return &entry;
  return nullptr;
}

bool control_enabled(const std::string &value) {
  return value == "1" || value == "true";
}

void start_payload(const PayloadEntry &entry) {
  pthread_t thread;
  auto *info = new PayloadEntry(entry);
  if (pthread_create(&thread, nullptr, load_payload_thread, info) == 0) {
    pthread_detach(thread);
    return;
  }
  delete info;
  notify("notify.payload.launch_failed", entry.path.c_str(), entry.tid.c_str());
}

} // namespace

static OnPressResult prefix_id_payload_run(OnPressContext &ctx) {
  if (ctx.id.rfind(kRunPrefix, 0) != 0) {
    return OnPressResult::NotMine;
  }
  PayloadEntry *entry = payload_for_control(ctx.id, kRunPrefix);
  if (!entry)
    return OnPressResult::Consumed;

  char pid_path[256];
  const int pid = static_cast<int>(shellui_payload_resolve_recorded_pid(
      entry->tid.c_str(), pid_path, sizeof(pid_path)));
  if (!control_enabled(ctx.value) && pid > 1) {
    LOG_DEBUG("killing recorded payload pid: %d (%s)", pid,
              entry->tid.c_str());
    IPC_Client::getInstance(false).ForceKillPID(pid);
    unlink(pid_path);
    notify("notify.process.killed", entry->name.c_str());
  } else if (control_enabled(ctx.value) && pid <= 1) {
    LOG_DEBUG("Payload %s not running", entry->tid.c_str());
    start_payload(*entry);
  }
  return OnPressResult::Consumed;
}

static OnPressResult prefix_id_auto_payload(OnPressContext &ctx) {
  if (ctx.id.rfind(kAutoStartPrefix, 0) != 0) {
    return OnPressResult::NotMine;
  }
  PayloadEntry *entry = payload_for_control(ctx.id, kAutoStartPrefix);
  if (!entry)
    return OnPressResult::Consumed;

  const std::string auto_path = entry->shellui_path + ".auto_start";
  LOG_DEBUG("Auto start path: %s", auto_path.c_str());
  if (!control_enabled(ctx.value)) {
    unlink(auto_path.c_str());
  } else {
    const int fd = open(auto_path.c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0666);
    if (fd < 0)
      notify("notify.payload.autostart_file");
    else
      close(fd);
  }
  return OnPressResult::Consumed;
}

static OnPressResult set_payload_schedule(OnPressContext &ctx, bool priority) {
  ctx.dirty = false;
  PayloadEntry *entry = payload_for_control(
      ctx.id, priority ? kPriorityPrefix : kDelayPrefix);
  if (!entry)
    return OnPressResult::Consumed;

  OnionPayloadConfig config;
  onion_payload_config_load(entry->shellui_path.c_str(), &config);
  const int maximum = priority ? ONION_PAYLOAD_PRIORITY_MAX : ONION_PAYLOAD_DELAY_MAX;
  char *end = nullptr;
  errno = 0;
  const long value = std::strtol(ctx.value.c_str(), &end, 10);
  if (ctx.value.empty() || ctx.value.find_first_not_of("0123456789") !=
                               std::string::npos ||
      errno == ERANGE || !end || *end || value < 0 || value > maximum) {
    notify("notify.payload.config_invalid", maximum);
  } else {
    (priority ? config.priority : config.delay_seconds) = static_cast<int>(value);
    if (!onion_payload_config_save(entry->shellui_path.c_str(), &config))
      notify("notify.payload.config_save_failed", entry->name.c_str());
  }

  // Rebind the persisted value, including after rejected input or failed writes.
  onion_payload_config_load(entry->shellui_path.c_str(), &entry->config);
  const std::string saved = std::to_string(
      priority ? entry->config.priority : entry->config.delay_seconds);
  MonoDomain *domain = mono_domain_get ? mono_domain_get() : Root_Domain;
  if (!domain)
    domain = Root_Domain;
  if (ctx.element && domain && set_value_method && mono_string_new && mono_runtime_invoke) {
    MonoString *text = mono_string_new(domain, saved.c_str());
    if (text) {
      void *args[] = {text};
      MonoObject *exception = nullptr;
      mono_runtime_invoke(set_value_method, ctx.element, args, &exception);
      if (exception)
        LOG_ERROR("Failed to restore payload config control value");
    }
  }
  return OnPressResult::Consumed;
}

static const OnPressPrefixEntry kPrefix[] = {
    {kPriorityPrefix, +[](OnPressContext &ctx) {
       return set_payload_schedule(ctx, true);
     }},
    {kDelayPrefix, +[](OnPressContext &ctx) {
       return set_payload_schedule(ctx, false);
     }},
    {kAutoStartPrefix, prefix_id_auto_payload},
    {kRunPrefix, prefix_id_payload_run},
};

const OnPressPrefixEntry *onpress_payloads_prefix(size_t *count) {
  *count = sizeof(kPrefix) / sizeof(kPrefix[0]);
  return kPrefix;
}

/**
 * "Load XML patches" button on the Payloads page. Scans the console's own
 * data folder plus every attached USB slot for *.xml files and copies them
 * into /data/BombaHen/patches/xml.
 */
OnPressResult onpress_load_xml_patches(OnPressContext &ctx) {
  ctx.dirty = false;
  if (!ensure_xml_patches_dir()) {
    notify("notify.payload.xml_patches_dir_failed", kXmlPatchesDestDir);
    return OnPressResult::Handled;
  }

  static const char *kSourceDirs[] = {
      "/user/data/BombaHen/patches/xml",
      "/mnt/usb0/BombaHen/patches/xml", "/mnt/usb0/patches/xml",
      "/mnt/usb1/BombaHen/patches/xml", "/mnt/usb1/patches/xml",
      "/mnt/usb2/BombaHen/patches/xml", "/mnt/usb2/patches/xml",
      "/mnt/usb3/BombaHen/patches/xml", "/mnt/usb3/patches/xml",
  };

  int total = 0;
  for (const char *source_dir : kSourceDirs)
    total += copy_xml_patches_from(source_dir);

  if (total > 0)
    notify("notify.payload.xml_patches_loaded", total);
  else
    notify("notify.payload.xml_patches_none");
  return OnPressResult::Handled;
}

static const OnPressExactEntry kPayloadsExact[] = {
    {"id_payloads_load_xml_patches", onpress_load_xml_patches},
};

const OnPressExactEntry *onpress_payloads_exact(size_t *count) {
  *count = sizeof(kPayloadsExact) / sizeof(kPayloadsExact[0]);
  return kPayloadsExact;
}
