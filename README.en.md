# RC Board · Open Hardware Board Library

> A collection of competition-robot mainboards from team **天工芯锐 (TianGong XinRui)**, organised **by chip family**.
> One directory per board, each shipping its schematic, fabrication-ready Gerber, pin-by-pin reference and a minimal firmware example.

<p align="left">
  <a href="https://github.com/LinuxRedchen/RC_Board"><img alt="GitHub" src="https://img.shields.io/badge/GitHub-RC__Board-181717?logo=github"></a>
  <img alt="Hardware" src="https://img.shields.io/badge/hardware-CERN--OHL--W--2.0-blue">
  <img alt="Firmware" src="https://img.shields.io/badge/firmware-MIT-green">
  <img alt="EDA" src="https://img.shields.io/badge/EDA-EasyEDA%20Pro-orange">
</p>

[中文](README.md) · [Structure](docs/repo-structure.md) · [Contributing](CONTRIBUTING.md)

---

## Boards

| Family | Board | Version | MCU | Size | Status |
| --- | --- | --- | --- | --- | --- |
| **ESP32** | [ESP32RC Mainboard](ESP32/ESP32RC-V1.2/) | V1.2 | ESP32-S3 | 99 × 65 mm | ✅ Ready to fabricate |
| **ESP32** | [ESP32RC Car Drive+Control](ESP32/ESP32RC-Car-V1.0/) | V1.0 | ESP32-S3 | 99.9 × 76.1 mm | ✅ Ready to fabricate |
| **STM32** | — | — | — | — | 🚧 Planned |

> ✅ fabricated and verified, Gerber ready to order · 🚧 in design · 📦 archived (kept for reference only)

| | |
| --- | --- |
| ![ESP32RC V1.2](ESP32/ESP32RC-V1.2/docs/images/board-3d.png) | ![ESP32RC Car V1.0](ESP32/ESP32RC-Car-V1.0/docs/images/pcb-preview.png) |
| ESP32RC Mainboard V1.2 | ESP32RC Car Drive+Control V1.0 |

## How the repo is organised

```
RC_Board/
├── ESP32/                          chip family (level 1 = family)
│   ├── README.md                   family index
│   ├── ESP32RC-V1.2/               one board per directory (mainboard)
│   │   ├── README.md               features, usage, build notes
│   │   ├── CHANGELOG.md            history of this board
│   │   ├── docs/                   hardware notes, pinout, bring-up, release checklist
│   │   ├── hardware/               source / schematic / pcb / bom / 3d
│   │   └── firmware/               firmware examples for this board
│   └── ESP32RC-Car-V1.0/           same layout (drive + control board)
├── STM32/                          reserved for the STM32 family
├── docs/                           repo-level docs (structure, adding a board)
├── tools/                          repo-level scripts (release, Gerber rendering)
├── LICENSE                         hardware licence (CERN-OHL-W-2.0), covers all boards
├── LICENSE-CODE                    firmware licence (MIT), covers all firmware
├── CONTRIBUTING.md
└── CHANGELOG.md                    repo-level changes
```

**Two levels only.** Family directory named after the chip family (`ESP32`, `STM32`, …), board directory named `<FAMILY>RC-V<major>.<minor>`. Adding a board means copying a structure — never touching the root — see [structure doc](docs/repo-structure.md).

## Where to go

| I want to… | Go to |
| --- | --- |
| Fabricate a board | [ESP32RC-V1.2 › quick start](ESP32/ESP32RC-V1.2/README.en.md#build--flash) → grab `hardware/pcb/ESP32RC-V1.2-Gerber.zip` |
| Build a drive + control car | [ESP32RC Car V1.0 › build & flash](ESP32/ESP32RC-Car-V1.0/README.en.md#build--flash) |
| Look up a pin | [V1.2 pinout](ESP32/ESP32RC-V1.2/docs/pinout.md) · [Car V1.0 pinout](ESP32/ESP32RC-Car-V1.0/docs/pinout.md) |
| Understand the power tree | [V1.2 notes](ESP32/ESP32RC-V1.2/docs/hardware.md) · [Car V1.0 notes](ESP32/ESP32RC-Car-V1.0/docs/hardware.md) |
| Flash something | [V1.2 getting started](ESP32/ESP32RC-V1.2/docs/getting-started.md) · [Car V1.0 getting started](ESP32/ESP32RC-Car-V1.0/docs/getting-started.md) |
| Modify and re-release | [Structure](docs/repo-structure.md) + `tools/publish.sh` / `tools/release.sh` |

## Repo-level tools

| Script | Purpose |
| --- | --- |
| `tools/gerber_preview.py` | Render Gerber to PNG to verify an export |
| `tools/publish.sh` | Bind the remote and push `main` |
| `tools/release.sh` | Tag and publish a release for one board, attaching Gerber and schematic |

```bash
tools/gerber_preview.py ESP32/ESP32RC-V1.2/hardware/pcb/gerber -o preview.png
tools/release.sh ESP32/ESP32RC-V1.2 --dry-run
```

## Licence

| Content | Licence |
| --- | --- |
| Hardware design (schematic, PCB, mechanical, BOM) | [CERN-OHL-W-2.0](LICENSE) |
| Firmware and scripts | [MIT](LICENSE-CODE) |
| Documents and images | CC BY 4.0 |

You may clone, modify and sell boards built from these files, provided the copyright notice is kept and hardware modifications are published under the same terms.

## Team

Team **天工芯锐** — lead 孙红晨 (RedChen); class 24 物联 2 班; members 程凯峰、徐杰、于晨曦、李烨、刘元鹤. Season 26.

## Disclaimer

Provided as-is, without warranty of any kind. These boards switch lithium battery current — evaluate the risks yourself when soldering, powering and installing them. The authors accept no liability for damage arising from their use.
