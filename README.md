# RC Board · 开源主控板库

> 「天工芯锐」战队的机器人主控板合集，**按芯片系列归类**。
> 每块板一个独立目录，自带原理图、可下单的 Gerber、逐脚引脚定义和最小固件示例。

<p align="left">
  <a href="https://github.com/LinuxRedchen/RC_Board"><img alt="GitHub" src="https://img.shields.io/badge/GitHub-RC__Board-181717?logo=github"></a>
  <img alt="Hardware" src="https://img.shields.io/badge/hardware-CERN--OHL--W--2.0-blue">
  <img alt="Firmware" src="https://img.shields.io/badge/firmware-MIT-green">
  <img alt="EDA" src="https://img.shields.io/badge/EDA-%E7%AB%8B%E5%88%9BEDA%20%E4%B8%93%E4%B8%9A%E7%89%88-orange">
</p>

[English](README.en.md) · [目录规范](docs/repo-structure.md) · [贡献指南](CONTRIBUTING.md)

---

## 板卡索引

| 系列 | 板卡 | 版本 | 主控 | 尺寸 | 状态 |
| --- | --- | --- | --- | --- | --- |
| **ESP32** | [ESP32RC 一代主控板](ESP32/ESP32RC-V1.2/) | V1.2 | ESP32-S3 | 99 × 65 mm | ✅ 可打板 |
| **ESP32** | [ESP32RC Car 驱控一体](ESP32/ESP32RC-Car-V1.0/) | V1.0 | ESP32-S3 | 99.9 × 76.1 mm | ✅ 可打板 |
| **STM32** | — | — | — | — | 🚧 规划中 |

> 状态含义：✅ 已打样验证、Gerber 可直接下单 · 🚧 设计中 · 📦 已归档（仅存档，不再维护）

| | |
| --- | --- |
| ![ESP32RC V1.2](ESP32/ESP32RC-V1.2/docs/images/board-3d.png) | ![ESP32RC Car V1.0](ESP32/ESP32RC-Car-V1.0/docs/images/pcb-preview.png) |
| ESP32RC 一代主控板 V1.2 | ESP32RC Car 驱控一体 V1.0 |

## 仓库怎么组织

```
RC_Board/
├── ESP32/                          芯片系列（一级目录 = 系列）
│   ├── README.md                   系列索引
│   ├── ESP32RC-V1.2/               一块板 = 一个目录（主控板）
│   │   ├── README.md               板卡说明、特性、复刻须知
│   │   ├── CHANGELOG.md            这块板的版本历史
│   │   ├── docs/                   硬件说明、引脚定义、上手、发布清单
│   │   ├── hardware/               source / schematic / pcb / bom / 3d
│   │   └── firmware/               这块板的固件示例
│   └── ESP32RC-Car-V1.0/           同结构（驱控一体）
├── STM32/                          预留：后续 STM32 系列放这里
├── docs/                           仓库级文档（目录规范、新增板卡流程）
├── tools/                          仓库级脚本（发布、Gerber 渲染）
├── LICENSE                         硬件许可（CERN-OHL-W-2.0），覆盖全部板卡
├── LICENSE-CODE                    固件许可（MIT），覆盖全部固件
├── CONTRIBUTING.md                 贡献指南
└── CHANGELOG.md                    仓库级变更（结构、新增板卡）
```

**约定**：一层系列、两层板卡。系列名用芯片家族（`ESP32` / `STM32` / …），板卡目录名用 `<系列>RC-V<主>.<次>`，例如 `ESP32/ESP32RC-V1.2`。新增板卡照 [目录规范](docs/repo-structure.md) 复制结构即可，不需要改根目录。

## 快速索引

| 我想… | 去哪里 |
| --- | --- |
| 直接打板复刻 | [ESP32RC-V1.2 › 快速开始](ESP32/ESP32RC-V1.2/README.md#快速开始) → 下载 `hardware/pcb/ESP32RC-V1.2-Gerber.zip` |
| 做驱控一体的车 | [ESP32RC Car V1.0 › 快速开始](ESP32/ESP32RC-Car-V1.0/README.md#快速开始) |
| 查某个引脚接哪 | [V1.2 引脚](ESP32/ESP32RC-V1.2/docs/pinout.md) · [Car V1.0 引脚](ESP32/ESP32RC-Car-V1.0/docs/pinout.md) |
| 看电源架构 | [V1.2 硬件说明](ESP32/ESP32RC-V1.2/docs/hardware.md) · [Car V1.0 硬件说明](ESP32/ESP32RC-Car-V1.0/docs/hardware.md) |
| 烧个固件试试 | [V1.2 快速上手](ESP32/ESP32RC-V1.2/docs/getting-started.md) · [Car V1.0 快速上手](ESP32/ESP32RC-Car-V1.0/docs/getting-started.md) |
| 改板并重新发布 | [目录规范](docs/repo-structure.md) + `tools/publish.sh` / `tools/release.sh` |

## 仓库级工具

| 脚本 | 用途 |
| --- | --- |
| `tools/gerber_preview.py` | Gerber → PNG 渲染，用来校验导出文件是否完整 |
| `tools/publish.sh` | 绑定远端并推送 `main`（换机器、换仓库时用） |
| `tools/release.sh` | 按板卡打 tag 并发布 Release，自动挂上 Gerber 与原理图 |

```bash
tools/gerber_preview.py ESP32/ESP32RC-V1.2/hardware/pcb/gerber -o preview.png
tools/release.sh ESP32/ESP32RC-V1.2 --dry-run
```

## 许可证

| 内容 | 许可 |
| --- | --- |
| 硬件设计（原理图、PCB、结构、BOM） | [CERN-OHL-W-2.0](LICENSE) |
| 固件与脚本 | [MIT](LICENSE-CODE) |
| 文档与图片 | CC BY 4.0 |

可自由复刻、修改、商用，但需保留版权声明；对硬件的修改需以同样方式开源。

## 团队

| | |
| --- | --- |
| 团队 | 天工芯锐 |
| 队长 | 孙红晨（RedChen） |
| 班级 | 24 物联 2 班 |
| 成员 | 程凯峰、徐杰、于晨曦、李烨、刘元鹤 |
| 赛季 | 26 赛季 |

## 声明

本项目按「现状」提供，不附带任何明示或暗示的担保。板卡涉及锂电池与大电流回路，上电、焊接、装车请自行评估风险；因使用本设计造成的任何损失，作者不承担责任。
