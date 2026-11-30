/* Writes the HomeUI top-nav bomb icon from the daemon itself, so it exists
 * even when the daemon is launched directly (payload sender) and the
 * bootstrapper never ran. */

#include <onion/fs.h>
#include <onion/log.h>

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/_iovec.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <unistd.h>

#ifndef BOMBAHEN_NAV_ICON
#define BOMBAHEN_NAV_ICON "../../bootstrapper/assets/bombahen_sicon.png"
#endif

__asm__(
    ".global nav_icon_start\n"
    ".type   nav_icon_start, @object\n"
    ".align  16\n"
    "nav_icon_start:\n"
    ".incbin \"" BOMBAHEN_NAV_ICON "\"\n"
    "nav_icon_end:\n"
    ".global nav_icon_size\n"
    ".type   nav_icon_size, @object\n"
    ".align  4\n"
    "nav_icon_size:\n"
    ".int    nav_icon_end - nav_icon_start\n");

extern uint8_t nav_icon_start[];
extern const unsigned int nav_icon_size;

typedef struct NavIovec {
  const void *iov_base;
  size_t iov_length;
} NavIovec;

#define NAV_IOVEC(value) {.iov_base = (value), .iov_length = __builtin_strlen(value) + 1}

static bool nav_remount_system_ex(void) {
  NavIovec iov[] = {
      NAV_IOVEC("fstype"),   NAV_IOVEC("exfatfs"),
      NAV_IOVEC("fspath"),   NAV_IOVEC("/system_ex"),
      NAV_IOVEC("from"),     NAV_IOVEC("/dev/ssd0.system_ex"),
      NAV_IOVEC("large"),    NAV_IOVEC("yes"),
      NAV_IOVEC("timezone"), NAV_IOVEC("static"),
      NAV_IOVEC("async"),    {NULL, 0},
      NAV_IOVEC("ignoreacl"), {NULL, 0},
  };
  return nmount((struct iovec *)iov, sizeof(iov) / sizeof(iov[0]),
                MNT_UPDATE) == 0;
}

bool daemon_write_nav_icon(void) {
  static const char kPath[] = "/system_ex/vsh_asset/bombahen.png";
  struct stat st;

  if (stat(kPath, &st) == 0 && (unsigned long long)st.st_size == nav_icon_size) {
    LOG_INFO("[nav-icon] already present (%u bytes)", nav_icon_size);
    return true;
  }

  const bool remounted = nav_remount_system_ex();
  LOG_INFO("[nav-icon] remount /system_ex: %s", remounted ? "ok" : "failed");
  (void)mkdir("/system_ex/vsh_asset", 0777);

  const bool ok = write_file_atomic(kPath, nav_icon_start, nav_icon_size);
  LOG_INFO("[nav-icon] write %s: %s", kPath, ok ? "ok" : "FAILED");
  return ok;
}
