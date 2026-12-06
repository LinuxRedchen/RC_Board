[← 板卡说明](../README.md) · [ESP32 系列](../../README.md)

# 引脚定义 · ESP32RC-Car-V1.0

本文所有对应关系**直接取自工程文件的网络表**（`hardware/bom/netlist-ESP32RC-Car-V1.0.csv`），不是按丝印推测的。
涉及功能名称时与原理图第 4 页「引脚」一致。

---

## 1. 主控 U5 · ESP32-S3-WROOM-1-N16R8

41 脚模组（16 MB Flash / 8 MB PSRAM，板载 PCB 天线）。下表只列接了东西的脚，未列出的脚悬空。

| 模组脚 | 网络 / 信号 | 用途 | GPIO |
| --- | --- | --- | --- |
| 1 | `DGND` | 地 | — |
| 2 | `3V3_POWER` | 模组供电（U1 ME6217 输出） | — |
| 3 | `CHIP_PU` | 复位，`EN1` 按键 + `C21` 1 µF + `R14` 10 k | EN |
| 4 | `IO4` | 按键 KEY1（`SW4`） | IO4 |
| 5 | `IO5` | 按键 KEY2（`SW7`） | IO5 |
| 6 | `IO6` | 按键 KEY3（`SW8`） | IO6 |
| 7 | `IO7` | 按键 KEY4（`SW5`） | IO7 |
| 8 | `IMU_SCL` | 板载 IMU SPI 时钟 | IO15 |
| 9 | `IMU_SDA` | 板载 IMU SPI MOSI | IO16 |
| 10 | `IMU_SDO` | 板载 IMU SPI MISO | IO17 |
| 11 | `IMU_CS` | 板载 IMU 片选 | IO18 |
| 12 | `IO8` | USB-A 手柄口 5 V 使能（`U9` SY6280，高有效） | IO8 |
| 13 | `IO19` | ESP32-S3 原生 USB D− | IO19 |
| 14 | `IO20` | ESP32-S3 原生 USB D+ | IO20 |
| 15 | `IO3` | 红外接收 `IR_RX`（H2-3） | IO3 |
| 16 | `IO46` | 测试点 `TP1` | IO46 |
| 17 | `IMU_INT1` | 板载 IMU 中断 | IO9 |
| 18 | `IO10` | OLED 时钟 `OLED_SCK`（U16-3） | IO10 |
| 19 | `IO11` | OLED 数据 `OLED_SDA`（U16-4） | IO11 |
| 20 | `IO12` | 循迹 P1-1 | IO12 |
| 21 | `IO13` | 红外发送 `IR_TX`（H2-4） | IO13 |
| 22 | `IO14` | 舵机 2 PWM（H7-3） | IO14 |
| 23 | `IO21` | 舵机 1 PWM（H6-3） | IO21 |
| 24 | `IO47` | 编码器 B 相（H5-3 `E2B`） | IO47 |
| 25 | `IO48` | 编码器 A 相（H5-4 `E2A`） | IO48 |
| 26 | `IO45` | 循迹 P1-6 | IO45 |
| 27 | `BOOT` | `SW3` + `R15` 10 k，拉低进下载模式 | IO0 |
| 28 | `IO35` | 循迹 P1-2 | IO35 |
| 29 | `IO36` | 循迹 P1-3 | IO36 |
| 30 | `IO37` | 循迹 P1-4 | IO37 |
| 31 | `IO38` | 循迹 P1-5 | IO38 |
| 32 | `IO39` | 编码器 B 相（H4-3 `E1B`） | IO39 |
| 33 | `IO40` | 编码器 A 相（H4-4 `E1A`） | IO40 |
| 34 | `IO41` | 电机 B PWM1（`M2PWM1`）→ `U15` → `U11` IN1 | IO41 |
| 35 | `IO42` | 电机 B PWM2（`M2PWM2`）→ `U15` → `U11` IN2 | IO42 |
| 36 | `U0RXD` | 串口接收（`U8` RXD） | IO44 |
| 37 | `U0TXD` | 串口发送（`U8` TXD） | IO43 |
| 38 | `IO2` | 电机 A PWM2（`M1PWM2`）→ `U15` → `U10` IN2 | IO2 |
| 39 | `IO1` | 电机 A PWM1（`M1PWM1`）→ `U15` → `U10` IN1 | IO1 |
| 40 / 41 | `DGND` | 地 / 散热焊盘 | — |

> `U0TXD/U0RXD` 是模组的默认串口脚，对应芯片 GPIO43 / GPIO44。这三个信号在网表里叫 `U0RXD`、`U0TXD`，不叫 `IO44/IO43`。

---

## 2. 电机与编码器

### H4 · 电机 A（6P，丝印 `MA1 MA2 EA EB V G`）

| 脚 | 网络 | 丝印 | 说明 |
| --- | --- | --- | --- |
| 1 | `M1O2` | MA2 | 电机 A 输出 2，来自 `U10`（AT8236） |
| 2 | `M_VCC` | V | 电机供电（= `+12V_PROC`，经 `Q2` 软开关） |
| 3 | `E1B` | EB | 编码器 B 相 → GPIO39 |
| 4 | `E1A` | EA | 编码器 A 相 → GPIO40 |
| 5 | `DGND` | G | 逻辑地 |
| 6 | `M1O1` | MA1 | 电机 A 输出 1，来自 `U10` |

### H5 · 电机 B（6P，丝印 `MB1 MB2 EA EB V G`）

| 脚 | 网络 | 说明 |
| --- | --- | --- |
| 1 | `M2O2` | 电机 B 输出 2（`U11`） |
| 2 | `M_VCC` | 电机供电 |
| 3 | `E2B` | 编码器 B 相 → GPIO47 |
| 4 | `E2A` | 编码器 A 相 → GPIO48 |
| 5 | `DGND` | 逻辑地 |
| 6 | `M2O1` | 电机 B 输出 1（`U11`） |

> **丝印是逆序印的**：`MA1` 实际在 6 脚、`MA2` 在 1 脚。接线前请对着插座缺口确认，不要按丝印从左到右顺序插。

### 驱动链路

```
GPIO1  ─┐
GPIO2  ─┤ U15 74LVC245（A1–A4 ↔ B1–B4）        ┌─ U10 AT8236 IN1/IN2 → OUT1/OUT2 → H4
GPIO41 ─┤ B1..B4 = M1PWM1/2、M2PWM1/2           │
GPIO42 ─┘ A1..A4 = MOTORA_OUT1/2、MOTORB_OUT1/2 ├─ U11 AT8236 IN1/IN2 → OUT1/OUT2 → H5
                                                 └─ VM = +12V_PROC
```

- `U15` 的 `VCC` 接 `VCC_3V3`，`OE` 直接接地（输出常使能），`A5–A8` 与 `B5–B8` 未用、接地。
- 电机端 `U17`（SMF15CA）做 TVS 钳位，`C28 / C29`（47 µF）为电机侧储能。

### H8 · 编码器电平选择（3P 跳线）

| 脚 | 网络 |
| --- | --- |
| 1 | `VCC_3V3` |
| 2 | `M_VCC`（= 电机供电） |
| 3 | `VCC_5V` |

跳线短接 **1–2** 给编码器 3.3 V，短接 **2–3** 给编码器 5 V。**只能短接相邻两脚，不要三脚全短**。

---

## 3. 传感器与显示

| 位号 | 功能 | 引脚定义 |
| --- | --- | --- |
| `U12` | 板载 IMU `LSM6DSRTR`（SPI） | SCL=IO15、SDA=IO16、SDO=IO17、CS=IO18、INT1=IO9、VDD=`VCC_3V3` |
| `H3` | 外接陀螺仪（7P） | 1 `DGND` · 2 `VCC_3V3` · 3 `IMU_SCL`(IO15) · 4 `IMU_SDA`(IO16) · 5 `IMU_SDO`(IO17) · 6 `IMU_CS`(IO18) · 7 `IMU_INT1`(IO9) |
| `U16` | 板载 OLED `HS96L03W2C08`（0.96″） | 1 GND · 2 `VCC_3V3` · 3 SCL=IO10 · 4 SDA=IO11 |
| `H2` | 红外收发（4P） | 1 `DGND` · 2 `VCC_3V3` · 3 `IR_RX`(IO3) · 4 `IR_TX`(IO13) |
| `P1` | 循迹模块（8P） | 1 IO12 · 2 IO35 · 3 IO36 · 4 IO37 · 5 IO38 · 6 IO45 · 7 `DGND` · 8 `VCC_5V` |

> `H3` 与 `U12` 是**同一组 SPI 总线**上的两个位置：板载 IMU 焊了 U12，外接用 H3。两处同时接设备会抢片选。

## 4. 舵机

| 位号 | 脚 1 | 脚 2 | 脚 3 |
| --- | --- | --- | --- |
| `H6` · 舵机 1 | `SGND` | `STEER_5V` | `STEER1IO` = GPIO21 |
| `H7` · 舵机 2 | `SGND` | `STEER_5V` | `STEER2IO` = GPIO14 |

`STEER_5V` 是独立的一路 5 V（`U14` 降压 → `D7` SS34 隔离），与逻辑 5 V `VCC_5V` 分开，避免舵机堵转拉低逻辑电源。
`SGND` 与 `DGND` 之间只有 `R41`（0 Ω）连接，属于「三地单点共地」。

## 5. 按键

| 位号 | 功能 | 网络 | GPIO |
| --- | --- | --- | --- |
| `SW3` | BOOT | `BOOT` | IO0 |
| `EN1` | 复位 | `CHIP_PU` | EN |
| `SW4` | KEY1 | `IO4` | IO4 |
| `SW7` | KEY2 | `IO5` | IO5 |
| `SW8` | KEY3 | `IO6` | IO6 |
| `SW5` | KEY4 | `IO7` | IO7 |

四个功能键都是「按下接 `DGND`」的直连方式，**依赖内部上拉**，代码里别把它们配成下拉。

## 6. 电源扩展与指示灯

| 位号 | 内容 |
| --- | --- |
| `H1` | 4P，四脚全是 `VCC_3V3` |
| `H9` | 4P，四脚全是 `VCC_5V` |
| `H10` | 4P，四脚全是 `DGND` |

| 指示灯 | 位号 | 取样点 |
| --- | --- | --- |
| 电源指示灯 | `LED3` | `+12V_PROC` |
| 主控指示灯 | `LED4` | `3V3_POWER`（模组供电） |
| 外设指示灯 | `LED6` | `VCC_3V3` |
| 5V 电指示灯 | `LED7` | `VCC_5V` |
| 舵机指示灯 | `LED5` | `STEER_5V` |

> 这 5 颗灯是**纯硬件指示**，不接 GPIO，MCU 无法控制，也不适合当状态灯用。

## 7. USB 与串口

| 位号 | 类型 | 连接 |
| --- | --- | --- |
| `U13` | Type-C 16P（`GT-USB-7010ASV`） | `USB_DP` / `USB_DN`、VBUS=`VCC_5V`、CC1/CC2 各 `R22/R23` 5.1 k 下拉 |
| `U8` | USB 转串口（型号未在工程中标注） | D+/D− = `USB_DP/DN`，TXD/RXD = `U0TXD/U0RXD`，DTR/RTS → `Q1` |
| `Q1` | `UMH3N` 双三极管 | DTR/RTS 组合出 `CHIP_PU` + `BOOT`，实现自动下载 |
| `USB1` | USB-A | 1 `VCC_5V` · 2 `USB_DN` · 3 `USB_DP` · 4 `DGND` |
| `USB3` | USB-A（手柄口） | 1 → `U9` 限流输出（IO8 使能）· 2/3 → `IO19/IO20`（经 `D9` `USBLC6-2SC6`）· 4 `DGND` |

> `USB1`、`U13`、`U8` 挂在**同一条** `USB_DP/DN` 总线上。USB1 是这个总线的第二个出口，同一时刻只插一个口。
> `USB3` 走的是 ESP32-S3 **原生 USB**（IO19/IO20），与上面那条总线不是一回事——2.4G 手柄接收器插这里。

## 8. 电源网络速查

| 网络 | 来源 | 去向 |
| --- | --- | --- |
| `BGND` | 电池／输入地 | `R39/R40/R41` 0 Ω → `PGND`/`DGND`/`SGND`、`D2`、`C36`、输入端子 |
| `+12V_PROC` | 输入 → `F1` → `D2` → `U6` → `Q2` | `U10/U11` VM、`U14/U19` 输入、`H4/H5` 的 `M_VCC` |
| `VCC_5V` | `U19` SCT2450 | `U1/U22` 输入、`P1`-8、`H9`、`U13` VBUS、`USB1`-1 |
| `STEER_5V` | `U14` SCT2450 → `D7` SS34 | `H6/H7`-2、`U7` TVS、`R52/R53` 分压（`LED5`） |
| `VCC_3V3` | `U22` ME6217 | 外设：`U12`、`U15`、`U16`、`H1/H2/H3/H8`、上拉电阻 |
| `3V3_POWER` | `U1` ME6217 | 只给 `U5` 模组、`U8`、指示灯 |
| `PGND` | `R39` → `BGND` | `U10/U11` 的 GND 与散热焊盘 |
| `DGND` | `R40` → `BGND` | 全部逻辑地 |
| `SGND` | `R41` → `BGND` | `H6/H7`-1 |
