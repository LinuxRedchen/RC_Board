[← 仓库总览](../../README.md) · [ESP32 系列](../README.md) · **ESP32RC-V1.2**

# 天工芯锐 ESP32 RC 一代 V1.2 主控板

> 为竞赛场景设计的一块 ESP32-S3 主控板：双电池 + 充放电管理、5 条独立电源轨、8 个传感器／执行器接口、光耦隔离输出。
> 硬件设计全开源，可直接复刻。

![板卡 3D 渲染](docs/images/board-3d.png)

<p align="left">
  <a href="https://github.com/LinuxRedchen/RC_Board"><img alt="GitHub" src="https://img.shields.io/badge/GitHub-RC__Board-181717?logo=github"></a>
  <img alt="License" src="https://img.shields.io/badge/hardware-CERN--OHL--W--2.0-blue">
  <img alt="Firmware" src="https://img.shields.io/badge/firmware-MIT-green">
  <img alt="EDA" src="https://img.shields.io/badge/EDA-%E7%AB%8B%E5%88%9BEDA%20%E4%B8%93%E4%B8%9A%E7%89%88-orange">
  <img alt="MCU" src="https://img.shields.io/badge/MCU-ESP32--S3-informational">
  <img alt="Version" src="https://img.shields.io/badge/version-V1.2-lightgrey">
</p>

[English](README.en.md) · [硬件说明](docs/hardware.md) · [引脚定义](docs/pinout.md) · [快速上手](docs/getting-started.md) · [发布检查清单](docs/release-checklist.md)

---

## 简介

本目录是「天工芯锐」战队 26 赛季 RC 主控板 V1.2 的硬件设计归档：原理图 PDF、可直接下单的 Gerber、逐脚引脚定义，以及一个最小可运行的固件示例。它是 [RC_Board](../../README.md) 仓库里 ESP32 系列的第一块板。

板卡把**主控、电源管理、多路 IO 扩展、状态指示**收进一块 4 层板上，目标是让整车线束只插不焊——电池、手柄、调试、屏幕、舵机、继电器、传感器全部走接插件，方便赛场快速拆装和排故。

## 主要特性

| 类别 | 说明 |
| --- | --- |
| 主控 | `U2` **ESP32-S3** 系列模组（41 脚）。依据：引脚含 `IO45–IO48`、`CHIP_PU` 命名、`IO19/IO20` 原生 USB |
| 调试 | `DBG` Type-C + `CH343P` 串口芯片 + `BOOT`(`SW3`) / 复位(`EN1`)，USB 直接烧录 |
| 通信 | 2 路 Type-C（`DBG` / `OTG`）+ 1 路 USB-A `手柄接口`（走 ESP32 原生 USB，`SY6280AAC` 限流供电） |
| 供电 | 双电池 + `IP5306` 充放电管理；`MP28167` 出 `DC+5V`、`SY8120B` 出 `DC3V3`、`ME6217` 出 `3V3`、`AMS1117` 出 `AMS3V3`，共 **5 条电源轨** |
| 状态指示 | 6 只 LED：低电量、电池电源、工作电源、外供电 5V、电源、外供电 3V（纯硬件，不占 GPIO） |
| 功能接口 | 8 个：`FIRE` `SOIL` `DHT11` `EXTRA`（3V3 供电，4 针）、`STEER` `DEV1` `DEV2`（DC+5V，3 针）、`RELAY`（2 针） |
| 隔离输出 | `STEERIO` / `RELAYIO` 经 `EL3H7C` 光耦隔离，输出 5 V 电平 |
| 扩展排针 | `U20` 1×12（IO3/46/9/10/11/12/13/14/21/47/48/45）、`U21` 1×11、`U13` 1×11；另有 `H2/H5/H6` 三只 6 针电源排针 |
| 总线 / 显示 | I²C `H9`（`IO3`/`IO7`）；SPI 屏 `H3`（8 针） |
| 工艺 | **99 × 65 mm**，4 层（信号 / GND 平面 / 电源平面 / 信号），1.6 mm 板厚，1 oz 铜，最小线宽 0.20 mm，4 × Ø3.1 安装孔 |

> 逐脚定义、丝印与原理图的差异、需要实测确认的两处，见 [docs/pinout.md](docs/pinout.md)。

## 功能框图

![功能框图](docs/images/block-diagram.svg)

## PCB

![PCB 叠层预览](docs/images/pcb-preview.png)

> 上图由仓库直接从 Gerber 渲染：红=顶层铜，蓝=底层铜，白=丝印，黄=板框。
> 板框 99 × 65 mm，L2 为完整地平面，L3 为分割电源平面。

打板文件在 [`hardware/pcb/`](hardware/pcb/)，`ESP32RC-V1.2-Gerber.zip` 可直接上传嘉立创下单。
工艺参数、叠层、孔径统计与下单步骤见 [hardware/pcb/README.md](hardware/pcb/README.md)。

## 目录结构

本板在仓库里的位置是 `ESP32/ESP32RC-V1.2/`，目录内结构：

```
ESP32/ESP32RC-V1.2/
├── README.md                    本文件
├── README.en.md                 English readme
├── CHANGELOG.md                 本板的版本历史与已知问题
├── docs/
│   ├── hardware.md              电源架构、接口、指示灯说明
│   ├── pinout.md                逐脚引脚定义（原理图核对版）
│   ├── getting-started.md       烧录与最小例程
│   ├── release-checklist.md     本板发布前必做事项
│   └── images/                  板卡图、框图、PCB 预览
├── hardware/
│   ├── source/                  立创EDA 工程源文件 ✅（加密，需密码）
│   ├── schematic/               原理图 PDF ✅
│   ├── pcb/                     Gerber 一键下单包 + 分层文件 ✅
│   ├── bom/                     物料清单、坐标文件（待补）
│   └── 3d/                      STEP / 结构文件（待补）
└── firmware/
    └── examples/io_test/        PlatformIO 例程：GPIO / I2C 自检
```

仓库级的许可、发布脚本与目录规范在根目录：[`../../LICENSE`](../../LICENSE)、[`../../tools/`](../../tools/)、[`../../docs/repo-structure.md`](../../docs/repo-structure.md)。

## 快速开始

### 1. 只想打板复刻

1. 下载 [`hardware/pcb/ESP32RC-V1.2-Gerber.zip`](hardware/pcb/ESP32RC-V1.2-Gerber.zip)。
2. 上传到嘉立创 / JLCPCB，按 [hardware/pcb/README.md](hardware/pcb/README.md) 里的参数表选 4 层、1.6 mm、沉金。
3. 焊接顺序：先贴 `IP5306` / `MP28167` 等电源芯片并上电验证 5 条电源轨，再贴模组与接插件。

### 2. 想改板

1. 安装 **立创EDA 专业版**（EasyEDA Pro）。
2. 打开 `hardware/source/ESP32RC-V1.2.epro2`。**该文件是加密的**，需要密码——获取方式与包内结构见 [hardware/source/README.md](hardware/source/README.md)；想免密码直接改设计，按同文档导出一份不加密的覆盖它。
3. 改动后请同步导出新的原理图 PDF 与 Gerber，见 [发布检查清单](docs/release-checklist.md)。

### 3. 烧录固件

```bash
git clone https://github.com/LinuxRedchen/RC_Board.git
cd RC_Board/ESP32/ESP32RC-V1.2/firmware/examples/io_test
pio run -t upload
```

详细步骤（驱动、串口、BOOT 按键时序）见 [docs/getting-started.md](docs/getting-started.md)。

## 复刻须知

- **电池**：`IP5306` 上电后要按一下电源键 `SW6` 才输出，别误判成板子没起来。电池接 `B+1 / B-1 / B+2`，极性别接反。
- **两条 5V 别混**：舵机接 `DC+5V`（`MP28167` 输出），`VOUT5V` 是 `IP5306` 的升压轨，两者不同源。
- **隔离口**：`STEERIO / RELAYIO` 是光耦输出的 5V 电平，不能直接接 3.3V 器件。
- **贴片物料**：`MP28167GQ-A`、`IP5306-CK` 为 QFN/ESOP 封装，手焊前先确认钢网与焊盘。
- **首板调试**：先不贴模组、不接电池，用外部稳压电源限流 200 mA 上电，确认 `3V3_ESP32` 与 `DC+5V` 正常后再装模组。

## 许可证

| 内容 | 许可 |
| --- | --- |
| 硬件设计（原理图、PCB、结构、BOM） | CERN-OHL-W-2.0 |
| 固件与脚本 | MIT |
| 文档与图片 | CC BY 4.0 |

你可以自由复刻、修改、商用，但需保留版权声明；对硬件的修改需以同样方式开源。许可证全文在仓库根目录：[LICENSE](../../LICENSE)、[LICENSE-CODE](../../LICENSE-CODE)。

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
