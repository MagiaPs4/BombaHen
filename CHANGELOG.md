# Changelog

All notable releases of **PS5-LiteJB** by **Edigax**.

## [v1.0.2] - 2026-12-08

### Stability, Size & Memory Optimization
- **Switched to Wobkot Relapse only:** Dropped legacy `poops.js` (`326 KB`) and Poops selection fallback across the orchestrator, installer UI, and modular build (Wobkot `728f988` already handles `3.00–13.60` fully offline).
- **Upgraded `ps5-elfldr` to `v0.28-8e1af35`:** Brings `enable_debug_mode()` reliability improvements before `ptrace` syscalls.
- **Updated core components:** Updated `ps5-unified-autoloader` (`0.1.8` + `Payload Manager v0.6.6`) and `ps5-webkit-remote-loader` (`0.3.2` metadata).
- **Low-memory flat UI across Tile App, Installer, and PC Host:** Removed blurred `box-shadow` and `radial-gradient` layers across `frontend/launcher/`, `frontend/installer/`, and `frontend/host/`, and inlined the `/app/index.html` pointer redirect so both User's Guide and the offline homescreen tile keep maximum WebKit memory headroom.
- **Fixed full test suite (`make test`):** Updated JS test harnesses for externalized `installer.js`, inline pointer redirect, and Relapse-only flow.

## [v1.0.1] - 2026-12-08

### Fixed
- **Fixed `"There is not enough free system memory"` error in `ps5-litejb-host`:** Added a lightweight User's Guide UI (`frontend/host/`) used exclusively by the Python setup host (`make host --ui-dir frontend/host`) to reduce WebView memory/GPU pressure while keeping `PS5_LiteJB` installer ELF & homescreen app behavior unchanged.
- Documented User's Guide reload (`△ Reload`) / clean reboot retry guidance in README and `pc-host/README.md`.
- Added automated GitHub Actions Release workflow (`.github/workflows/release.yml`) to build and publish ELF, Python host, Windows `.exe`, and `SHA256SUMS.txt` on version tags.

## [v1.0] - 2026-12-07

### Official First Release
- Minimal, fast offline WebKit jailbreak homescreen tile (`LITE00001`, port `18182`) supporting PS5 firmwares **3.00–13.60**.
- Updated **Wobkot** (`728f988`) with the offline Relapse fix (`RTA_DST | RTA_GATEWAY | RTA_AUTHOR`) and automatic `Poops` fallback for offline `7.00–12.00`.
- Built **ps5-unified-autoloader** with the latest **Payload Manager `v0.6.6`** embedded cleanly alongside `elfldr` `v0.27-b57d0e9`.
- Custom **PS5 Electric Blue** tile icon (`icon.svg` → `icon0.png` 512×512) and redesigned lightweight UI with 5-step status tracker and **Edigax** + open-source contributor credits.
- Modular codebase separating installer, launcher, and pointer HTML/CSS/JS assets and standalone release artifacts (`PS5_LiteJB_v1.0.elf`, `ps5-litejb-host_v1.0.py`, `SHA256SUMS.txt`).
