[← ESP32 series](../../README.md) · [Repository](../../README.md)

# TianGong XinRui ESP32RC Car Series — Integrated Drive & Control V1.0

> An ESP32-S3 car mainboard with **two onboard motor drivers**: ESP32-S3-WROOM-1, 2× AT8236,
> onboard IMU and OLED, plus power / encoder / servo / line-tracking / IR / gamepad headers.
> 99.9 × 76.1 mm, 4-layer PCB — one board runs a whole car.

<p align="left">
  <img alt="MCU" src="https://img.shields.io/badge/MCU-ESP32--S3--WROOM--1-informational">
  <img alt="Motor" src="https://img.shields.io/badge/driver-AT8236%20%C3%97%202-red">
  <img alt="PCB" src="https://img.shields.io/badge/PCB-4%20layer%20%C2%B7%2099.9%C3%9776.1%20mm-lightgrey">
  <img alt="Version" src="https://img.shields.io/badge/version-V1.0-blue">
</p>

[中文](README.md) · [Pinout](docs/pinout.md) · [Hardware notes](docs/hardware.md)

---

![PCB layout](docs/images/pcb-preview.png)

## Highlights

| Item | Detail |
| --- | --- |
| MCU | `U5` ESP32-S3-WROOM-1-N16R8 (16 MB flash / 8 MB PSRAM, PCB antenna) |
| Motor driver | `U10` / `U11` AT8236 ×2, single brushed DC, 6 A peak, driven from 12 V |
| Isolation | `U15` 74LVC245 buffers 4 PWM lines between MCU and drivers |
| Encoders | `E1A/E1B` → IO40/IO39, `E2A/E2B` → IO48/IO47 |
| IMU | `U12` LSM6DSRTR over SPI, plus `H3` for an external one |
| Display | `U16` 0.96″ OLED on I²C (IO10 / IO11) |
| Power | 12 V in → 2× SCT2450 buck (5 V, servo 5 V) → 2× ME6217 LDO (3.3 V, module 3.3 V) — 5 rails |
| Servos | `H6` / `H7` on a dedicated `STEER_5V` rail (IO21 / IO14) |
| Fabrication | 4 layers, 1.6 mm, 1 oz copper, min trace 0.2032 mm (8 mil), 207 vias Ø0.305–Ø0.8 mm |

## Block diagram

![Block diagram](docs/images/block-diagram.svg)

## Schematic

Four pages, shipped as page images for now (vector PDF pending):

| Page | Content | File |
| --- | --- | --- |
| 1 | Power: input, bucks, LDOs, bleeder, LEDs | [schematic-01-power.png](docs/images/schematic-01-power.png) |
| 2 | MCU, UART + auto-download, keys, headers | [schematic-02-mcu.png](docs/images/schematic-02-mcu.png) |
| 3 | Drivers, IO isolation, onboard IMU | [schematic-03-drive.png](docs/images/schematic-03-drive.png) |
| 4 | Function-name → GPIO map | [schematic-04-pinmap.png](docs/images/schematic-04-pinmap.png) |

## Repository layout

```
docs/         hardware notes, pinout, bring-up, release checklist, images
hardware/     source (.epro2, unencrypted) / schematic / pcb / bom / 3d
firmware/     PlatformIO example (pinout self-test)
```

## Order the PCB

The fabrication files are ready — no need to open the project:

1. Download [`hardware/pcb/ESP32RC-Car-V1.0-Gerber.zip`](hardware/pcb/ESP32RC-Car-V1.0-Gerber.zip) (687 KB, 17 files).
2. Upload it on the JLCPCB order page (`Upload Gerber file`).
3. Use the parameters in the [fabrication notes](hardware/pcb/README.md): **4 layers / 1.6 mm / 1 oz / ENIG / 100% flying probe**.
4. Glance at the [Gerber render](hardware/pcb/gerber-preview.png) to confirm the layer count before paying.

## Build & flash

```bash
git clone https://github.com/LinuxRedchen/RC_Board.git
cd RC_Board/ESP32/ESP32RC-Car-V1.0/firmware/examples/pinout_test
pio run -t upload
pio device monitor
```

## Before you power it up

- `H4`/`H5` silkscreen is printed in **reverse order**: `MA1` sits on pin 6, `MA2` on pin 1.
- The `H8` jumper must short only two adjacent pins — 1–2 for 3.3 V, 2–3 for 5 V.
- Never wire an encoder onto `M_VCC` (that is 12 V).
- Bring up the first board without motors, current-limited to 300 mA, and confirm all rails before soldering the module.

## Known issues

| Item | Status |
| --- | --- |
| `U8` (USB-UART) model not annotated in the project | ⚠️ Likely CH343P; check the physical marking |
| `Q2`, `D11` models not annotated | ⚠️ To be filled in |
| Type-C / `USB1` / `U8` share `USB_DP/DN` | ⚠️ Behaviour with both plugged in is untested |
| 2 of the Ø2.5 NPTH holes sit outside the board outline | ⚠️ Known EasyEDA export quirk, harmless — see [fabrication notes](hardware/pcb/README.md) |
| STEP, schematic PDF, pick-and-place | ❌ Pending export |

## License

Hardware under **CERN-OHL-W-2.0**, firmware under **MIT**. See [LICENSE](../../LICENSE) and [LICENSE-CODE](../../LICENSE-CODE).
