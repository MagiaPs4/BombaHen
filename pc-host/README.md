# PC setup host

The setup host is built via `third_party/ps5-webkit-remote-loader/tools/build_host.py`.
The generated `ps5-litejb-host_v<version>.py` embeds the Wobkot-based modular page
carrying the installer ELF and a TLS certificate, running Wobkot Relapse across
supported firmwares (`3.00–13.60`) using only Python's standard library.

Run the generated script, set the PS5's DNS to your PC/Mac's IP, then open
Settings → User's Guide. The setup host uses a dedicated lightweight User's Guide
UI (`frontend/host/`) while embedding the exact same `PS5_LiteJB_v<version>.elf`
installer. It may take a couple of tries (press Reload or perform a clean PS5
reboot and open User's Guide again if an attempt stops — it runs once per boot).
Once caching completes and installs, reboot once and launch **PS5 LiteJB** from
the homescreen. On systems requiring elevated privileges for ports 53/443, run
with `sudo`.

For a local HTTP check without DNS or HTTPS:

```sh
python3 ps5-litejb-host_v1.0.2.py --no-dns --no-https --http-port 8123
```

Use `--help` for upstream host options or `--extract <directory>` to extract the
embedded page. Build both versioned artifacts with `./build_release.sh`, or build
only the host from an existing installer ELF with:

```sh
make host HOST_PAYLOAD=releases/PS5_LiteJB_v1.0.2.elf
```
