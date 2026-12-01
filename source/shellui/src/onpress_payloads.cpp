/* Copyright (C) 2025 BombaHen / LightningMods — OnPress payloads / auto-start */
#include "onpress.hpp"
#include "shellui_payload_state.hpp"
#include <cerrno>
#include <cstdint>
#include <cstdlib>
#include <fcntl.h>
#include <pthread.h>
#include <string>
#include <unistd.h>

void *load_payload_thread(void *args);

namespace {

/*
 * Destination for user-supplied XML patch files. "Load XML patches" on the
 * Payloads page copies everything it can find in a same-named "patches/xml"
 * folder on the console or an attached USB drive here.
 *
 * shellui runs injected into SceShellCore and does not have the privileges
 * to create new directories or files under /data itself, so this is done by
 * asking the daemon to do it via IPC (IPC_Client::CopyDir / BREW_COPY_DIR),
 * the same way every other BombaHen feature that writes to /data does. The
 * daemon's copyRecursive() creates the whole destination path (mkdir -p)
 * before copying, so it does not matter whether /data/BombaHen/patches/xml
 * already exists.
 */
constexpr const char *kXmlPatchesDestDir = "/data/BombaHen/patches/xml";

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
 * "Load XML patches" button on the Payloads page. Asks the daemon (which has
 * the needed privileges, unlike shellui) to copy a same-named "patches/xml"
 * folder from the console's own data folder and every attached USB slot
 * into /data/BombaHen/patches/xml.
 */
OnPressResult onpress_load_xml_patches(OnPressContext &ctx) {
  ctx.dirty = false;

  // Guarantee the destination exists even if nothing is found to copy into
  // it yet, so the user can also just drop files there afterwards (e.g. via
  // FTP) without having to press this button again.
  auto &crit = IPC_Client::getInstance(false);
  const IPC_Ret dir_ret = crit.EnsureDir(kXmlPatchesDestDir);
  if (dir_ret != IPC_Ret::NO_ERROR) {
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

  int copied_from = 0;
  for (const char *source_dir : kSourceDirs) {
    uint64_t bytes = 0;
    // A source that does not exist comes back as NO_ERROR with bytes == 0
    // (see BREW_COPY_DIR on the daemon side) — that is the normal case for
    // most of these candidates and is not reported as a failure.
    if (crit.CopyDir(source_dir, kXmlPatchesDestDir, &bytes) ==
            IPC_Ret::NO_ERROR &&
        bytes > 0)
      ++copied_from;
  }

  if (copied_from > 0)
    notify("notify.payload.xml_patches_loaded", copied_from);
  else
    notify("notify.payload.xml_patches_none");
  return OnPressResult::Handled;
}

/**
 * "Search payloads from USB" button on the Payloads page. Asks the daemon to
 * copy any "payloads" folder it finds, by convention, on each attached USB
 * slot (/mnt/usb0, /mnt/usb1, ...) into /data/BombaHen/payloads, so those
 * ELFs show up in the list above without the USB stick needing to stay
 * plugged in.
 */
OnPressResult onpress_search_usb_payloads(OnPressContext &ctx) {
  ctx.dirty = false;

  auto &crit = IPC_Client::getInstance(false);
  constexpr const char *kPayloadsDestDir = "/data/BombaHen/payloads";
  const IPC_Ret dir_ret = crit.EnsureDir(kPayloadsDestDir);
  if (dir_ret != IPC_Ret::NO_ERROR) {
    notify("notify.payload.usb_payloads_dir_failed", kPayloadsDestDir);
    return OnPressResult::Handled;
  }

  static const char *kSourceDirs[] = {
      "/mnt/usb0/BombaHen/payloads", "/mnt/usb0/bombahen/payloads",
      "/mnt/usb0/payloads",
      "/mnt/usb1/BombaHen/payloads", "/mnt/usb1/bombahen/payloads",
      "/mnt/usb1/payloads",
      "/mnt/usb2/BombaHen/payloads", "/mnt/usb2/bombahen/payloads",
      "/mnt/usb2/payloads",
      "/mnt/usb3/BombaHen/payloads", "/mnt/usb3/bombahen/payloads",
      "/mnt/usb3/payloads",
  };

  int copied_from = 0;
  for (const char *source_dir : kSourceDirs) {
    uint64_t bytes = 0;
    // A USB slot with nothing plugged in, or with no "payloads" folder on
    // it, comes back as NO_ERROR with bytes == 0 — that is the normal case
    // for most of these candidates and is not reported as a failure.
    if (crit.CopyDir(source_dir, kPayloadsDestDir, &bytes) ==
            IPC_Ret::NO_ERROR &&
        bytes > 0)
      ++copied_from;
  }

  if (copied_from > 0)
    notify("notify.payload.usb_payloads_loaded", copied_from);
  else
    notify("notify.payload.usb_payloads_none");
  return OnPressResult::Handled;
}

static const OnPressExactEntry kPayloadsExact[] = {
    {"id_payloads_load_xml_patches", onpress_load_xml_patches},
    {"id_payloads_search_usb", onpress_search_usb_payloads},
};

const OnPressExactEntry *onpress_payloads_exact(size_t *count) {
  *count = sizeof(kPayloadsExact) / sizeof(kPayloadsExact[0]);
  return kPayloadsExact;
}
