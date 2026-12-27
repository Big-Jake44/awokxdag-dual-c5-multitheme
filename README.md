# AWOKxDAG Dual C5 Touch — Multi-Theme

Multi-theme restyle of [dagnazty/awokxdag](https://github.com/dagnazty/awokxdag) **v1.7.9** for the **AWOK Dual C5 Touch** (ESP32-C5, 240×320 portrait ILI9341).

This repository keeps the upstream AWOKxDAG source, MIT license, and credit to **dag nazty**. The change is an on-device theme picker. The upstream README is preserved as [README-upstream.md](README-upstream.md).

## Settings → Theme

Open **Settings**, then **Theme**. Tap a theme to apply it immediately. The choice is stored in NVS and survives reboot. **Restore defaults** returns to `Green / Orange`.

| Theme | Look |
| --- | --- |
| `Green / Orange` | Default. Neon green `0x3FE2` and neon orange `0xFC60` on a pitch-black background. |
| `Magenta / Cyan` | Style 1. Cyber magenta and electric cyan. |
| `xTxIxSxM` | Style 2. Tactical crimson and ice cyan. |
| `Stock AxD` | Original AWOKxDAG palette. |

The theme changes the shared UI colors (headers, cards, borders, Wardrive tiles, buttons, and status colors). Menu layout and touch targets stay the same as upstream, except the root Settings buttons are slightly shorter so the Theme row fits.

## Previews

These are UI mockups of the Home menu and the Solo Wardrive dashboard. The compiled firmware applies the matching color palette; it does not add the mockup's decorative scanlines, corner ticks, or chevrons.

### Green / Orange (default)

![Green / Orange preview](previews/preview_awokxdag_reskin_green_orange.png)

### Magenta / Cyan

![Magenta / Cyan preview](previews/preview_awokxdag_reskin_v1.png)

### xTxIxSxM

![xTxIxSxM preview](previews/preview_awokxdag_reskin_v2.png)

## Firmware

Merged image, flash at offset `0x0`:

[`firmware/AWOKxDAG_1.7.9_DualC5_Touch_MultiTheme_merged_0x0.bin`](firmware/AWOKxDAG_1.7.9_DualC5_Touch_MultiTheme_merged_0x0.bin)

- Size: 8,388,608 bytes
- SHA-256: `ee182d8fc131cdbca6aea9c7785de960ccf2bbb8ec858b6d35685670d3b805ec`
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

The binary passed header, partition, and string checks:

- ESP32-C5 image magic `0xE9` and chip ID `0x17` at the bootloader (`0x2000`) and the app (`0x10000`)
- Partition table at `0x8000`, `boot_app0` at `0xE000`
- No partition overlaps
- Theme names `Green / Orange`, `Magenta / Cyan`, `xTxIxSxM`, and `Stock AxD` are present in the image

**This binary has not yet been tested on physical hardware.**


## Standalone xTxIxSxM Edition

A separate locked edition lives in [`standalone-xTxIxSxM/`](standalone-xTxIxSxM/README.md). It keeps one splash-matched blood-red / ember / bone-white palette, shows the hooded possum boot splash, and brands the Home header `xTxIxSxM`. It has no Settings theme switcher.

![Standalone xTxIxSxM preview](standalone-xTxIxSxM/images/preview_awokxdag_xTxIxSxM.png)

- Details: [`standalone-xTxIxSxM/README.md`](standalone-xTxIxSxM/README.md)
- Firmware: [`standalone-xTxIxSxM/firmware/AWOKxDAG_1.7.9_DualC5_Touch_xTxIxSxM_merged_0x0.bin`](standalone-xTxIxSxM/firmware/AWOKxDAG_1.7.9_DualC5_Touch_xTxIxSxM_merged_0x0.bin)
- SHA-256: `0bf05acbf351de3ba177d821285df84b034aa265863abe2f9c02c555c44cfe50`

## Credit

Upstream project: [dagnazty/awokxdag](https://github.com/dagnazty/awokxdag), version 1.7.9, by dag nazty. Licensed under the MIT License; see [LICENSE](LICENSE) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
