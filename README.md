# AWOKxDAG Dual C5 Touch — Multi-Theme

Multi-theme restyle of [dagnazty/awokxdag](https://github.com/dagnazty/awokxdag) **v1.7.9** for the **AWOK Dual C5 Touch** (ESP32-C5, 240×320 portrait ILI9341).

This repository keeps the upstream AWOKxDAG source, MIT license, and credit to **dag nazty**. The upstream README is preserved as [README-upstream.md](README-upstream.md).

This repository contains three hardware-verified Dual C5 Touch builds, plus the standalone Ghost Bear edition:

| Edition | Folder | Boot splash | Theme switcher |
| --- | --- | --- | --- |
| **Multi-Theme** | repository root | Gaelic punk skull, held **5000 ms**, brightened and enlarged | Yes, **Settings → Theme**, five themes |
| **Standalone xTxIxSxM** | [`standalone-xTxIxSxM/`](standalone-xTxIxSxM/README.md) | Hooded possum, held **1800 ms** | No |
| **Standalone HellzGate** | [`standalone-HellzGate/`](standalone-HellzGate/README.md) | Watermark-free HellzGate splash, held **5000 ms** | No |
| **Standalone Ghost Bear** | [`standalone-GhostBear/`](standalone-GhostBear/README.md) | Ghost Bear splash (Ghostbear wordmark, hooded polar bear, `AWOKxDAG`), held **5000 ms** | No |

All four merged images flash at offset `0x0`. All four run first-boot automatic touch calibration.

## First-boot automatic touch calibration

On the first boot, or after a factory reset clears the saved calibration (`awok_tcal`), the firmware waits until the boot splash has finished and then starts the four-corner **Touch calibration** automatically. After the four corners are tapped, it returns to Home. Later boots reuse the saved calibration.

To recalibrate manually:

**Settings → Diagnostics → Touch calibration**

## Settings → Theme

Open **Settings**, then **Theme**. Tap a theme to apply it immediately. The choice is stored in NVS and survives reboot. **Restore defaults** returns to `Green / Orange`.

| Theme | Look |
| --- | --- |
| `Green / Orange` | Default. Neon green `0x3FE2` and neon orange `0xFC60` on a pitch-black background. |
| `Magenta / Cyan` | Cyber magenta and electric cyan. |
| `xTxIxSxM` | Blood red, ember, and bone white on black, matching the standalone xTxIxSxM palette. |
| `Stock AxD` | Original AWOKxDAG palette. |
| `Wired Hatters` | TWH purple `#7300E1` and neon green `#39FF14` on black, with pale lavender text. |

The theme changes the shared UI colors, including the Home tile borders and accents, so the Home tiles follow the selected theme. Menu layout and touch targets stay the same as upstream, except the root Settings buttons are slightly shorter so the Theme row fits.

## Previews

The Multi-Theme boot splash is the text-free Gaelic punk skull. This build brightens it and scales it to 1.5× so the skull, mohawk, and raised hand fill more of the 240×320 panel. The splash is held for 5 seconds.

![Brightened and enlarged Multi-Theme skull splash](previews/multitheme_splash_preview.png)

The older theme mockups below show the Home menu and the Solo Wardrive dashboard. The compiled firmware applies the matching color palette; it does not add the mockup's decorative scanlines, corner ticks, or chevrons.

### Green / Orange (default)

![Green / Orange preview](previews/preview_awokxdag_reskin_green_orange.png)

### Magenta / Cyan

![Magenta / Cyan preview](previews/preview_awokxdag_reskin_v1.png)

### xTxIxSxM

![xTxIxSxM preview](previews/preview_awokxdag_reskin_v2.png)

### Wired Hatters

![Wired Hatters preview](previews/preview_awokxdag_wired_hatters.png)

## Firmware

Merged image, flash at offset `0x0`:

[`firmware/AWOKxDAG_1.7.9_DualC5_Touch_MultiTheme_merged_0x0.bin`](firmware/AWOKxDAG_1.7.9_DualC5_Touch_MultiTheme_merged_0x0.bin)

- Size: 8,388,608 bytes
- SHA-256: `37b109dc8c9f869ea4946df3bda0c7a23a31d7a8716d7241592afeb06eb18ae9`
- Checksum file: [`firmware/SHA256SUMS.txt`](firmware/SHA256SUMS.txt)
- Board: AWOK Dual C5 Touch, touch CS GPIO 3, SD CS GPIO 10
- Build: `python3 scripts/build_firmware.py dual-c5-touch`

Verify the download:

```powershell
Get-FileHash .\firmware\AWOKxDAG_1.7.9_DualC5_Touch_MultiTheme_merged_0x0.bin -Algorithm SHA256
```

## Flash from Windows PowerShell

Replace `COMX` with the board's COM port. Bare `esptool` may not be on PATH; use `python -m esptool`.

```powershell
python -m esptool --chip esp32c5 --port COMX --baud 460800 write_flash 0x0 firmware/AWOKxDAG_1.7.9_DualC5_Touch_MultiTheme_merged_0x0.bin
```

Flash offset is `0x0`. The merged image already contains the bootloader, partition table, `boot_app0`, and application.

## Verification status

The Multi-Theme binary passed header, partition, and string checks:

- ESP32-C5 image magic `0xE9` and chip ID `0x17` at the bootloader (`0x2000`) and the app (`0x10000`)
- Partition table at `0x8000`, `boot_app0` at `0xE000`
- Theme names `Green / Orange`, `Magenta / Cyan`, `xTxIxSxM`, `Stock AxD`, and `Wired Hatters` are present in the image
- `Touch calibration` and the first-boot calibration log string are present in the image

The latest Multi-Theme, standalone xTxIxSxM, and standalone HellzGate builds include the four-corner touch calibration fix. The Multi-Theme `xTxIxSxM` theme uses the blood-red palette. All three were hardware-tested and confirmed good on December 27, 2026.

## Standalone xTxIxSxM Edition

A separate locked edition lives in [`standalone-xTxIxSxM/`](standalone-xTxIxSxM/README.md). It keeps one splash-matched blood-red / ember / bone-white palette, shows the hooded possum boot splash for **1800 ms**, and brands the Home header `xTxIxSxM`. It has no Settings theme switcher. It includes first-boot automatic touch calibration.

![Standalone xTxIxSxM preview](standalone-xTxIxSxM/images/preview_awokxdag_xTxIxSxM.png)

- Details: [`standalone-xTxIxSxM/README.md`](standalone-xTxIxSxM/README.md)
- Firmware: [`standalone-xTxIxSxM/firmware/AWOKxDAG_1.7.9_DualC5_Touch_xTxIxSxM_merged_0x0.bin`](standalone-xTxIxSxM/firmware/AWOKxDAG_1.7.9_DualC5_Touch_xTxIxSxM_merged_0x0.bin)
- SHA-256: `90d19fc2d3fb83f119980c94be970c284b533eba8dda77172a85b6bf62e03be1`
- Flash offset: `0x0`

## Standalone HellzGate Edition

A separate locked edition lives in [`standalone-HellzGate/`](standalone-HellzGate/README.md). It uses a crimson and metallic silver-white / steel-gray palette on black, with no ice cyan. It shows the watermark-free HellzGate boot splash for **5000 ms** and brands the Home header `HellzGate`. It has no Settings theme switcher and does not use the xTxIxSxM branding. It includes first-boot automatic touch calibration.

![Standalone HellzGate preview](previews/hellzgate_ui_preview.png)

- Details: [`standalone-HellzGate/README.md`](standalone-HellzGate/README.md)
- Firmware: [`standalone-HellzGate/firmware/AWOKxDAG_1.7.9_DualC5_Touch_HellzGate_merged_0x0.bin`](standalone-HellzGate/firmware/AWOKxDAG_1.7.9_DualC5_Touch_HellzGate_merged_0x0.bin)
- SHA-256: `257d964bbc28f88390beef50e3953f5c62099c37562462626132e54a81fed778`
- Flash offset: `0x0`

## Standalone Ghost Bear Edition

A separate locked edition lives in [`standalone-GhostBear/`](standalone-GhostBear/README.md). It is the standalone HellzGate edition with the Ghost Bear boot splash and `Ghost Bear` branding. It uses the same crimson and metallic silver-white / steel-gray palette on black, with no ice cyan. The boot splash shows the white Ghostbear wordmark at the top, the hooded polar bear emblem centered on pure black, and `AWOKxDAG` in crimson across the bottom, held for **5000 ms**. The Home header reads `Ghost Bear`. It has no Settings theme switcher. It includes first-boot automatic touch calibration.

![Standalone Ghost Bear preview](previews/ghostbear_ui_preview.png)

- Details: [`standalone-GhostBear/README.md`](standalone-GhostBear/README.md)
- Firmware: [`standalone-GhostBear/firmware/AWOKxDAG_1.7.9_DualC5_Touch_GhostBear_merged_0x0.bin`](standalone-GhostBear/firmware/AWOKxDAG_1.7.9_DualC5_Touch_GhostBear_merged_0x0.bin)
- SHA-256: `07725e422af104f45103b9f6e9be632a1ef9e1ec549a993002c05d8e5a67eb56`
- Flash offset: `0x0`
- Status: compiled and image-checked; not yet hardware-tested

## Credit

Upstream project: [dagnazty/awokxdag](https://github.com/dagnazty/awokxdag), version 1.7.9, by dag nazty. Licensed under the MIT License; see [LICENSE](LICENSE) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
