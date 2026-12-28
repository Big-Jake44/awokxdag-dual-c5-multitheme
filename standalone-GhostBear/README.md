# Standalone Ghost Bear Edition

Standalone AWOKxDAG **1.7.9** firmware for the **AWOK Dual C5 Touch** (ESP32-C5, 240×320 portrait ILI9341).

This edition is locked to one look. It does **not** include the Settings theme switcher and does not include the Multi-Theme palettes.

On-screen branding uses `Ghost Bear` on the Home header and the About screen. It uses the same locked standalone layout, with the Ghost Bear boot splash and Ghost Bear branding. It uses the same black, crimson, and steel palette, the same 5-second splash hold, and the same first-boot automatic touch calibration.

## What's different

| | Multi-Theme edition | Standalone Ghost Bear edition |
| --- | --- | --- |
| Themes | Five themes, switchable in **Settings → Theme** | One locked palette |
| Look | Starts on `Green / Orange` | Crimson, metallic silver-white, and steel-gray on black. No ice cyan. |
| Boot splash | Gaelic punk skull, held 5000 ms | Ghost Bear splash (Ghostbear wordmark, hooded polar bear emblem, `AWOKxDAG`), held **5000 ms** |
| Home header | `AxD` | `Ghost Bear` |
| Touch calibration | First-boot automatic calibration | First-boot automatic calibration |

## First-boot automatic touch calibration

On the first boot, or after a factory reset clears the saved calibration (`awok_tcal`), the firmware waits until the boot splash has finished and then starts the four-corner **Touch calibration** automatically. After the four corners are tapped, it returns to Home. Later boots reuse the saved calibration.

To recalibrate manually:

**Settings → Diagnostics → Touch calibration**

## Palette

- Deep black background `0x0000` and charcoal panel `0x0841` (`#08080A`)
- Rich crimson accent `0xE0C7` (`#E01838`)
- Metallic silver-white `0xE73D` (`#E2E6EC`)
- Steel-gray muted text `0xA577` (`#A6AEB8`)
- Crisp off-white foreground `0xF79D` (`#F2F0EA`)

## Preview

The 240×320 Ghost Bear boot splash: white Ghostbear wordmark at the top, the hooded polar bear emblem centered on pure black, and `AWOKxDAG` in crimson across the bottom.

![Ghost Bear boot splash](images/ghostbear_splash_240x320.png)

The boot splash beside both pages of the Home menu, with the `Ghost Bear` header.

![Ghost Bear splash and Home preview](images/ghostbear_ui_preview.png)

The boot splash beside the Settings → Display menu (`Screen sleep`, `Brightness`, `Boot splash`, `Back`). There is no theme switcher in this standalone build.

![Ghost Bear splash and Display menu](images/ghostbear_splash_and_display_menu.png)

## Hardware

- Board: AWOK Dual C5 Touch
- Chip: ESP32-C5
- Display: 240×320 portrait ILI9341
- Touch CS: GPIO 3
- SD CS: GPIO 10
- GPS: UART1, RX GPIO 14, TX GPIO 13

Wardriving, dual-band 2.4/5 GHz Wi-Fi, BLE, GPS, SD, and touch are the AWOKxDAG 1.7.9 Dual C5 Touch features.

## Firmware

Merged image, flash at offset `0x0`:

[`firmware/AWOKxDAG_1.7.9_DualC5_Touch_GhostBear_merged_0x0.bin`](firmware/AWOKxDAG_1.7.9_DualC5_Touch_GhostBear_merged_0x0.bin)

- Size: 8,388,608 bytes
- SHA-256: `f69bfd762394a5c7b867615bb3ebc84f7756a6cac069f1a0e56218f3aaef1211`
- Checksum file: [`firmware/SHA256SUMS.txt`](firmware/SHA256SUMS.txt)

Verify the download:

```powershell
Get-FileHash .\standalone-GhostBear\firmware\AWOKxDAG_1.7.9_DualC5_Touch_GhostBear_merged_0x0.bin -Algorithm SHA256
```

## Flash from Windows PowerShell

Replace `COMX` with the board's COM port. Bare `esptool` may not be on PATH; use `python -m esptool`.

```powershell
python -m esptool --chip esp32c5 --port COMX --baud 460800 write_flash 0x0 standalone-GhostBear/firmware/AWOKxDAG_1.7.9_DualC5_Touch_GhostBear_merged_0x0.bin
```

Flash offset is `0x0`. The merged image already contains the bootloader, partition table, `boot_app0`, and application.

## Verification

- ESP32-C5 image magic `0xE9` and chip ID `0x17` at the bootloader (`0x2000`) and the app (`0x10000`)
- Partition table at `0x8000`, `boot_app0` at `0xE000`
- The `Ghost Bear` branding string is present in the app
- The Ghost Bear 240×320 RGB565 splash data is embedded in the app
- `Touch calibration` is present in the app

This standalone Ghost Bear build compiled cleanly and passed the image checks above. It has not yet been flashed to a physical board.

## Source

Standalone source is in [`src/`](src/). Build the Dual C5 Touch target with:

```bash
python3 scripts/build_firmware.py dual-c5-touch
```

## Credit

Based on [dagnazty/awokxdag](https://github.com/dagnazty/awokxdag) v1.7.9 by dag nazty. MIT License.
