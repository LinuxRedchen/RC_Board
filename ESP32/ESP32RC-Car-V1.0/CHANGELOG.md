[← 板卡说明](../README.md) · [仓库级变更](../../CHANGELOG.md)

# ESP32RC-Car-V1.0 更新日志

本文件只记这块板；目录结构、新增板卡等仓库级变更见[根 CHANGELOG](../../CHANGELOG.md)。

## [Unreleased]

### 待补
- 原理图矢量 PDF（当前为 4 张页面图）
- STEP 结构文件
- BOM 中 8 行「型号未标注」的物料型号

## [v1.0] - 2026-12-06

首个开源版本。工程文件由「天工芯锐」用立创EDA 专业版 4.1.126 绘制，最近更新 2026-12-06。

### 新增
- 工程源文件：`hardware/source/ESP32RC-Car-V1.0.epro2`（**未加密**，1.8 MiB，SHA-256 `8c1be36e…`）
- 原理图 4 页页面图：电源 / 主控 / 驱动 / 引脚
- `docs/pinout.md`：逐脚定义，数据取自工程网络表（107 个网络，62 个具名）
- `docs/hardware.md`：5 条电源轨、三地单点共地、板框与叠层实测数据
- `docs/images/block-diagram.svg`：功能框图
- `docs/images/pcb-preview.png`：由工程 PCB 数据渲染的布局图
- `hardware/pcb/`：**可直接下单的 Gerber 包**（687 KB / 17 文件，含 4 层线路、丝印、阻焊、钢网、钻孔、飞针数据）+ 解压后的 `gerber/` + `gerber-preview.png`（由 Gerber 渲染的预览）+ 下单参数说明 `README.md`
- `hardware/bom/`：`BOM-ESP32RC-Car-V1.0.csv`（73 行 / 158 元件）+ `netlist-ESP32RC-Car-V1.0.csv`
- `firmware/examples/pinout_test`：上电自检（芯片信息、I²C 扫 OLED、读 IMU `WHO_AM_I`、按键 / 编码器 / 循迹状态，可选电机与舵机测试宏）

### 板卡规格
- 主控 `U5` ESP32-S3-WROOM-1-N16R8；驱动 `U10/U11` AT8236 ×2；隔离 `U15` 74LVC245
- 板框 99.900 × 76.073 mm（R3 圆角），四层 1.6 mm，1 oz 铜，最细走线 0.2032 mm（8 mil）
- 金属化孔 284 个 = 207 过孔（Ø0.305 ×194 / Ø0.5 ×9 / Ø0.8 ×4）+ 73 元件孔 + 4 安装孔；非金属化孔 18 个
- 安装孔 4 × Ø3.2 金属化（M3），孔心距 93.345 × 69.596 mm
- 接口：电机 ×2、舵机 ×2、编码器电平、循迹、红外、陀螺仪、电源扩展 ×3、USB-A 手柄口、Type-C 串口

### 已知问题
- `U8`（USB 转串口）型号未在工程中标注，按封装疑似 CH343P；`Q2`、`D11` 同样未标注
- `U13`（Type-C）、`USB1`（USB-A）、`U8` 共用 `USB_DP/DN` 总线，两处同插的行为未实测
- `H3` 与板载 `U12` 共用一组 SPI，同时接设备会抢片选
- `H4/H5` 电机座丝印逆序印刷（`MA1` 实际在 6 脚），接线需对照插座缺口
- `H8` 若选 5 V 档给编码器供电，编码器输出直连 3.3 V GPIO，板上无电平转换
- `Drill_NPTH_Through.DRL` 中 2 个 Ø2.5 孔落在板框外（Y=79.1），为立创一键导出的已知现象，不影响成品
- 原理图 PDF、STEP、坐标文件仍未导出
