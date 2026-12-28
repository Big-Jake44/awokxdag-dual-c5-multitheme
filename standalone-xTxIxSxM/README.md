# Standalone xTxIxSxM Edition

Standalone AWOKxDAG **1.7.9** firmware for the **AWOK Dual C5 Touch** (ESP32-C5, 240×320 portrait ILI9341).

This edition is locked to one look. It does **not** include the Settings theme switcher and does not include the other Multi-Theme palettes.

On-screen branding uses the exact name `xTxIxSxM` (lowercase `x`, capital `T`, lowercase `x`, capital `I`, lowercase `x`, capital `S`, lowercase `x`, capital `M`) on the Home header, the About screen, and the screen test. Plain `TISM` / `tism` is not used as UI branding.

## What's different from the Multi-Theme edition

| | Multi-Theme edition | Standalone `xTxIxSxM` edition |
| --- | --- | --- |
| Themes | Five themes, switchable in **Settings → Theme** | One locked palette |
| Default look | `Green / Orange` | Blood red, ember, bone white, and silver gray, matched to the possum splash |
| Boot splash | Gaelic punk skull, held 5000 ms | Cleaned 240×320 hooded possum splash, held **1800 ms** |
| Home header | `AxD` | `xTxIxSxM` |
| Touch calibration | First-boot automatic calibration | First-boot automatic calibration |

## First-boot automatic touch calibration

On the first boot, or after a factory reset clears the saved calibration (`awok_tcal`), the firmware waits until the boot splash has finished and then starts the four-corner **Touch calibration** automatically. After the four corners are tapped, it returns to Home. Later boots reuse the saved calibration.

To recalibrate manually:

**Settings → Diagnostics → Touch calibration**

## Palette

Sampled from the possum splash:

- Pitch-black background `0x0000` and charcoal panel `0x0841` (`#08080A`)
- Blood-red primary `0xE903` (`#EF2018`), matching the red ring, eyes, and dripping logo
- Ember / ruby secondary `0xD206` (`#D64131`), matching the keyboard glow and hood highlights
- Bone white `0xEF1A` and cool silver-gray `0xB5B7` for text and values

## Preview

Left: the 240×320 RGB565 possum boot splash. Right: the Home screen with the `xTxIxSxM` header.

![xTxIxSxM preview](images/preview_awokxdag_xTxIxSxM.png)

![xTxIxSxM splash](images/xTxIxSxM_splash_240x320.png)

The splash artwork itself still shows the dripping **TISM** lettering inside the red ring. That image was left unchanged. The surrounding chat text outside the ring was removed. The firmware UI branding is `xTxIxSxM`.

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

[`firmware/AWOKxDAG_1.7.9_DualC5_Touch_xTxIxSxM_merged_0x0.bin`](firmware/AWOKxDAG_1.7.9_DualC5_Touch_xTxIxSxM_merged_0x0.bin)

- Size: 8,388,608 bytes
- SHA-256: `90d19fc2d3fb83f119980c94be970c284b533eba8dda77172a85b6bf62e03be1`
- Checksum file: [`firmware/SHA256SUMS.txt`](firmware/SHA256SUMS.txt)

Verify the download:

```powershell
Get-FileHash .\standalone-xTxIxSxM\firmware\AWOKxDAG_1.7.9_DualC5_Touch_xTxIxSxM_merged_0x0.bin -Algorithm SHA256
```

## Flash from Windows PowerShell

Replace `COMX` with the board's COM port. Bare `esptool` may not be on PATH; use `python -m esptool`.

```powershell
python -m esptool --chip esp32c5 --port COMX --baud 460800 write_flash 0x0 standalone-xTxIxSxM/firmware/AWOKxDAG_1.7.9_DualC5_Touch_xTxIxSxM_merged_0x0.bin
```

Flash offset is `0x0`. The merged image already contains the bootloader, partition table, `boot_app0`, and application.

## Verification

- ESP32-C5 image magic `0xE9` and chip ID `0x0017` at the bootloader (`0x2000`) and the app (`0x10000`)
- Partition table at `0x8000`, `boot_app0` at `0xE000`
- The possum splash is present in the app
- The `xTxIxSxM` branding string is present in the app
- `Touch calibration` is present in the app

This standalone xTxIxSxM auto-calibration build was hardware-tested and confirmed good on December 27, 2026.

## Source

Standalone source is in [`src/`](src/). Build the Dual C5 Touch target with:

```bash
python3 scripts/build_firmware.py dual-c5-touch
```

## Credit

Based on [dagnazty/awokxdag](https://github.com/dagnazty/awokxdag) v1.7.9 by dag nazty. MIT License.
