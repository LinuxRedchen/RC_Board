[← 板卡说明](README.md) · [仓库级变更](../../CHANGELOG.md)

# ESP32RC-V1.2 更新日志

本文件只记这块板；目录结构、新增板卡等仓库级变更见[根 CHANGELOG](../../CHANGELOG.md)。

本项目遵循 [语义化版本](https://semver.org/lang/zh-CN/)。硬件版本号印在板面丝印（当前 `V1.2`）。

## [V1.2] - 2026-11-28

首个开源版本。

### 新增
- 原理图 PDF：`hardware/schematic/schematic-V1.2.pdf`（SCH_Schematic1，2026-11-27 更新）
- Gerber 打板包：`hardware/pcb/ESP32RC-V1.2-Gerber.zip` + `hardware/pcb/gerber/`（17 文件，4 层 + 3 份钻孔 + 飞针）
- 工程源文件：`hardware/source/ESP32RC-V1.2.epro2`（1.9 MiB，SHA-256 `ccb6584…`）——作者发布原件的**加密存档**，打开需密码，详见图目录内 README
- `hardware/pcb/README.md`：叠层、实测尺寸（99.0 × 65.0 mm）、孔径统计、打样参数表、下单步骤
- `docs/images/pcb-preview.png`：由 Gerber 直接渲染的叠层预览
- `docs/pinout.md`：按原理图核对的逐脚定义（U2 41 脚、U20/U21/U13 排针、H3 屏口、H9 I²C、8 个功能口、按键、电源网络）
- `docs/hardware.md`：五条电源轨架构、器件清单、指示灯与按键说明
- `docs/images/block-diagram.svg`：功能框图
- `firmware/examples/io_test`：上电自检（芯片信息 / I²C 扫描 / 按键读取 / 排针翻转）

### 修正（相对初版丝印推测）
- 主控确认为 **ESP32-S3**（引脚含 IO45–IO48、`CHIP_PU`、原生 USB）
- Type-C 实为 **2 路**（`U5` / `U6`），`U21` 是 11 针排针；另有一路 USB-A `手柄接口`
- `U20` 为 **12 脚**（IO3/46/9/10/11/12/13/14/21/47/48/45），不是 16 脚
- `U13` / `U21` 均为 **1×11** 单排
- 电源改为 `IP5306` + `MP28167` + `SY8120B` + `ME6217` + `AMS1117`，取消"2 片 AMS1117"说法
- 功能口名称以原理图网络名为准：`FIRE` `SOIL` `DHT11` `EXTRA` `STEER` `DEV1` `DEV2` `RELAY`
- 板框与工艺参数改为 Gerber 实测值（此前为估值）

### 已知问题
- `STEERIO` / `RELAYIO` 驱动脚：光耦 LED 侧标 `IO1 / IO2`，等价表标 `IO17 / IO21`，**同一份图两处冲突**，待实测
- 屏口 `H3` 的 8 个信号名（BLK/CS/DC/RST…）由丝印逆序推定，待万用表确认
- `SW5` 与 `DEV1_IO` 共用 `IO6`，插设备会误触按键
- `U7` / `U10` / `U9` 的地线在 PCB 丝印上标 `GND`，原理图网络为 `PGND`（两者经 `R30 0Ω` 单点相连，功能等效但标注不一致）

### 待补
- **未加密**的 `.epro2`（覆盖同名文件即可；导出步骤与验证见 `hardware/source/README.md`）
- BOM、坐标文件（Pick and Place）、STEP

---

## 版本记录模板

```
## [Vx.y] - YYYY-MM-DD

### 新增
### 变更
### 修复
### 已知问题
```
