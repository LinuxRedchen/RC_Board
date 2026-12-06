[← ESP32 系列](../../README.md) · [仓库总览](../../README.md)

# 天工芯锐 ESP32RC 一代 Car 系列 — 驱控一体 V1.0

> 一块把**主控和两路电机驱动焊在一起**的小车主板：ESP32-S3 + 2× AT8236 + 板载 IMU + OLED，
> 电源、编码器、舵机、循迹、红外、手柄接口一次配齐。99.9 × 76.1 mm 四层板，单板即可跑完整台车。

<p align="left">
  <img alt="MCU" src="https://img.shields.io/badge/MCU-ESP32--S3--WROOM--1-informational">
  <img alt="Motor" src="https://img.shields.io/badge/driver-AT8236%20%C3%97%202-red">
  <img alt="PCB" src="https://img.shields.io/badge/PCB-4%20layer%20%C2%B7%2099.9%C3%9776.1%20mm-lightgrey">
  <img alt="Version" src="https://img.shields.io/badge/version-V1.0-blue">
  <img alt="Hardware" src="https://img.shields.io/badge/hardware-CERN--OHL--W--2.0-blue">
</p>

[English](README.en.md) · [引脚定义](docs/pinout.md) · [硬件说明](docs/hardware.md) · [快速上手](docs/getting-started.md)

---

## 板卡外观

![PCB 布局](docs/images/pcb-preview.png)

## 主要特性

| 类别 | 说明 |
| --- | --- |
| 主控 | `U5` ESP32-S3-WROOM-1-N16R8（16 MB Flash / 8 MB PSRAM，板载 PCB 天线） |
| 电机驱动 | `U10` / `U11` AT8236 ×2，单路直流有刷，峰值 6 A，12 V 直驱 |
| 隔离 | `U15` 74LVC245 缓冲 4 路 PWM，GPIO 与驱动端隔开 |
| 编码器 | 两路 A/B 相输入：`E1A/E1B` → IO40/IO39，`E2A/E2B` → IO48/IO47 |
| 姿态 | 板载 `U12` LSM6DSRTR（SPI），另有 `H3` 可外接 |
| 显示 | 板载 `U16` 0.96″ OLED（I²C，IO10/IO11） |
| 供电 | 12 V 输入 → 双路 SCT2450 降压（5 V / 舵机 5 V）→ 双 ME6217（3.3 V / 模组 3.3 V），共 5 条轨 |
| 舵机 | `H6` / `H7` 两路，独立 `STEER_5V` 供电（IO21 / IO14） |
| 传感器 | 循迹 `P1`（6 路）、红外 `H2`、编码器电平 `H8` 跳线选择 |
| 手柄 | `USB3` USB-A，2.4G 接收器走 ESP32 原生 USB（IO19/IO20），5 V 经 `U9` 限流开关（IO8 使能） |
| 调试 | `U13` Type-C + `U8` USB 转串口 + `U1` 自动下载电路 |
| 按键 | `SW4/SW7/SW8/SW5` = KEY1–4（IO4/5/6/7），`SW3`=BOOT，`EN1`=复位 |
| 工艺 | 4 层，1.6 mm，1 oz 铜，最细 0.2032 mm（8 mil），207 个过孔 Ø0.305–Ø0.8 mm |

## 功能框图

![功能框图](docs/images/block-diagram.svg)

## 原理图

工程文件里的原理图共 4 页，仓库内以页面图形式提供（矢量 PDF 待导出）：

| 页 | 内容 | 文件 |
| --- | --- | --- |
| 1 | 电源：输入、降压、LDO、泄放、指示灯 | [schematic-01-power.png](docs/images/schematic-01-power.png) |
| 2 | 主控：模组、串口与自动下载、按键、各功能口插座 | [schematic-02-mcu.png](docs/images/schematic-02-mcu.png) |
| 3 | 驱动：AT8236 ×2、IO 隔离、板载 IMU | [schematic-03-drive.png](docs/images/schematic-03-drive.png) |
| 4 | 引脚：功能名到 GPIO 的对应表 | [schematic-04-pinmap.png](docs/images/schematic-04-pinmap.png) |

## 目录结构

```
ESP32RC-Car-V1.0/
├── README.md  README.en.md  CHANGELOG.md
├── docs/
│   ├── hardware.md              电源架构、功能区块、装配注意、已知问题
│   ├── pinout.md                逐脚定义（取自网络表）
│   ├── getting-started.md       烧录与最小例程
│   ├── release-checklist.md     发布前必做事项
│   └── images/                  板卡预览、4 页原理图、功能框图
├── hardware/
│   ├── source/                  立创EDA 工程源文件（未加密）
│   ├── schematic/               （待导出 PDF）
│   ├── pcb/                     ✅ 可直接下单的 Gerber + 渲染预览 + 下单参数
│   ├── bom/                     BOM + 完整网络表
│   └── 3d/                      （待导出 STEP）
└── firmware/
    └── examples/pinout_test/    PlatformIO：引脚自检 + 串口打印
```

## 快速开始

### 1. 直接打板

打板文件已就绪，**不需要打开工程**：

1. 下载 [`hardware/pcb/ESP32RC-Car-V1.0-Gerber.zip`](hardware/pcb/ESP32RC-Car-V1.0-Gerber.zip)（687 KB，17 个文件）。
2. 嘉立创下单页 → `上传 Gerber 文件` → 选这个 ZIP。
3. 参数照 [打板说明](hardware/pcb/README.md#下单参数嘉立创照填即可) 填：**4 层 / 1.6 mm / 1 oz / 沉金 / 飞针 100%**。
4. 下单前扫一眼 [Gerber 渲染预览](hardware/pcb/gerber-preview.png)，确认层数没导错。

> 想先看板子长什么样，[`hardware/pcb/gerber-preview.png`](hardware/pcb/gerber-preview.png) 是直接由本目录 Gerber 渲染的，不是效果图。

### 2. 看硬件 / 改设计

1. 安装 **立创EDA 专业版**（EasyEDA Pro 4.1 及以上）。
2. 打开 [`hardware/source/ESP32RC-Car-V1.0.epro2`](hardware/source/ESP32RC-Car-V1.0.epro2)（**未加密**，直接能打开）。
3. 改完重新导出 Gerber 时，按 [发布清单](docs/release-checklist.md) A 节替换 `hardware/pcb/` 里的文件。

### 3. 烧固件

```bash
git clone https://github.com/LinuxRedchen/RC_Board.git
cd RC_Board/ESP32/ESP32RC-Car-V1.0/firmware/examples/pinout_test
pio run -t upload
pio device monitor
```

### 4. 上电顺序

先接 12 V（`DC2` 或 `KF301` 端子），再按 `U6` 开关。五颗指示灯会依次亮：电源（12 V）→ 5V → 主控（3.3 V）→ 外设 → 舵机。
**首次上电不要插电机**，先用串口确认 `+12V_PROC` 与 3.3 V 正常。

## 接线前必看

- `H4`/`H5` 的丝印是**逆序**印的：`MA1` 在 6 脚、`MA2` 在 1 脚。
- `H8` 跳线只能短接相邻两脚，三脚全短会短接 3.3 V 与 5 V。
- 电机线接 `M1O1/M1O2`，编码器接 `E1A/E1B`，**不要**把编码器接到 `M_VCC`（12 V）。
- 详见 [引脚定义](docs/pinout.md) 与 [硬件说明](docs/hardware.md) 第 6 节。

## 已知问题

| 项 | 状态 |
| --- | --- |
| `U8`（USB 转串口）型号未在工程中标注 | ⚠️ 按封装疑似 CH343P，装机前以实物丝印为准 |
| `Q2`、`D11` 型号未标注 | ⚠️ 需补 |
| Type-C / USB-A(`USB1`) / `U8` 共用 `USB_DP/DN` | ⚠️ 同时插两个口的行为未实测 |
| 非金属化孔文件有 2 个 Ø2.5 孔落在板框外 | ⚠️ 立创一键导出的已知现象，不影响成品，见 [打板说明](hardware/pcb/README.md#三个一定要知道的点) |
| STEP、原理图 PDF、坐标文件 | ❌ 待导出 |
| BOM 中 8 行「型号未标注」 | ⚠️ 采购前需补齐 |

## 团队

| 角色 | 成员 |
| --- | --- |
| 队长 | RedChen |
| 成员 | 程凯峰、徐杰、于晨曦、李烨、刘元鹤 |

## 许可

硬件按 **CERN-OHL-W-2.0** 开源，可复刻、可改、可商用，修改后的硬件需以同样方式开源；固件为 **MIT**。
详见仓库根目录 [LICENSE](../../LICENSE) 与 [LICENSE-CODE](../../LICENSE-CODE)。
