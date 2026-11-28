[← Repository index](../../README.en.md) · [ESP32 family](../README.md) · **ESP32RC-V1.2**

# TianGong XinRui ESP32 RC Mainboard V1.2

> An ESP32-S3 mainboard for competition robots: dual battery with charge management, five independent power rails, eight sensor/actuator ports and optocoupler-isolated outputs.
> Fully open hardware — clone it, build it, improve it.

![Board 3D render](docs/images/board-3d.png)

[中文](README.md) · [Hardware](docs/hardware.md) · [Pinout](docs/pinout.md) · [Getting started](docs/getting-started.md)

---

## Overview

This directory holds the hardware design of the "TianGong XinRui" team's 26-season RC mainboard V1.2: schematic PDF, fabrication-ready Gerber, a pin-by-pin reference and a minimal firmware example. It is the first board of the ESP32 family in the [RC_Board](../../README.en.md) repository.

The board packs **MCU, power management, IO expansion and status indication** onto a single 4-layer PCB. Every external device — battery, gamepad, debug link, display, servo, relay, sensor — connects through a header, so the vehicle can be assembled and serviced trackside without soldering.

## Highlights

| Item | Detail |
| --- | --- |
| MCU | `U2` **ESP32-S3** module, 41 pins (inferred from `IO45–IO48`, `CHIP_PU` naming and native USB on `IO19/IO20`) |
| Debug | `DBG` Type-C + `CH343P` USB-UART bridge + `BOOT`(`SW3`) / reset(`EN1`) |
| Ports | 2× Type-C (`DBG` / `OTG`) + 1× USB-A gamepad port on the ESP32 native USB, current-limited by `SY6280AAC` |
| Power | `IP5306` charger + `MP28167` → `DC+5V`, `SY8120B` → `DC3V3`, `ME6217` → `3V3`, `AMS1117` → `AMS3V3` — five rails |
| Indicators | 6 LEDs driven by hardware levels only (no GPIO cost) |
| Ports (IO) | 8 function ports: `FIRE` `SOIL` `DHT11` `EXTRA` (4-pin, 3V3), `STEER` `DEV1` `DEV2` (3-pin, DC+5V), `RELAY` (2-pin) |
| Isolated out | `STEERIO` / `RELAYIO` through `EL3H7C` optocouplers, 5 V level |
| Expansion | `U20` 1×12, `U21` 1×11, `U13` 1×11 GPIO headers; `H2/H5/H6` 6-pin power headers |
| Bus / display | I²C `H9` (`IO3`/`IO7`), SPI TFT `H3` (8-pin) |
| Fabrication | **99 × 65 mm**, 4 layers (signal / GND plane / power plane / signal), 1.6 mm, 1 oz copper, 0.20 mm min trace, 4× Ø3.1 mounting holes |

## PCB

![PCB layer preview](docs/images/pcb-preview.png)

> Rendered straight from the Gerber files: red = top copper, blue = bottom copper, white = silkscreen, yellow = outline.
> 99 × 65 mm outline, solid GND plane on L2, split power planes on L3.

Fabrication files live in [`hardware/pcb/`](hardware/pcb/). `ESP32RC-V1.2-Gerber.zip` can be uploaded to JLCPCB as-is; stack-up, drill statistics and order settings are documented in [hardware/pcb/README.md](hardware/pcb/README.md).

## Board layout

This board lives at `ESP32/ESP32RC-V1.2/` in the repository:

```
ESP32/ESP32RC-V1.2/
├── README.md          this file
├── README.en.md       English readme
├── CHANGELOG.md       board history and known issues
├── docs/              hardware notes, pinout, bring-up, release checklist, images
├── hardware/          source / schematic ✅ / pcb ✅ / bom (pending) / 3d (pending)
└── firmware/          PlatformIO example
```

Repo-level licence, tools and structure rules sit at the root: [`../../LICENSE`](../../LICENSE), [`../../tools/`](../../tools/), [`../../docs/repo-structure.md`](../../docs/repo-structure.md).

## Build & flash

```bash
git clone https://github.com/LinuxRedchen/RC_Board.git
cd RC_Board/ESP32/ESP32RC-V1.2/firmware/examples/io_test
pio run -t upload
```

See [docs/getting-started.md](docs/getting-started.md) for driver setup, port selection and the BOOT-button sequence.

## Before you power it up

- `IP5306` stays off until you press the power key `SW6` — that is not a dead board.
- Two different 5 V rails: servos go to `DC+5V` (`MP28167`), **not** `VOUT5V` (`IP5306` boost).
- `STEERIO` / `RELAYIO` are optocoupler outputs at 5 V; never wire them straight to a 3.3 V part.
- Bring up a fresh board with a current-limited supply (200 mA) and no module fitted; verify `3V3_ESP32` and `DC+5V` before soldering the module.

## License

| Content | License |
| --- | --- |
| Hardware design | CERN-OHL-W-2.0 |
| Firmware | MIT |
| Documentation | CC BY 4.0 |

You may clone, modify and sell boards built from these files, provided the copyright notice is kept and hardware modifications are published under the same terms. Licence texts at the repo root: [LICENSE](../../LICENSE), [LICENSE-CODE](../../LICENSE-CODE).

## Team

Team **天工芯锐** — lead 孙红晨 (RedChen); class 24 物联 2 班; members 程凯峰、徐杰、于晨曦、李烨、刘元鹤. Season 26.

## Disclaimer

Provided as-is, without warranty of any kind. This board switches lithium battery current — evaluate the risks yourself when soldering, powering and installing it. The authors accept no liability for damage arising from its use.
