# 快速上手

## 1. 准备

| 项目 | 说明 |
| --- | --- |
| 烧录口 | `DBG`（Type-C，位号 `U6`） |
| 串口芯片 | `CH343P`（`U1`），装 WCH CH343 驱动（Win10/11 一般免驱） |
| BOOT | `SW3`（拉低 `IO0`） |
| 复位 | `EN1`（拉低 `CHIP_PU`），也是独立复位键 |
| 电源键 | `SW6`（接 `IP5306 KEY`）：**用电池时必须按一下才出电** |
| 工具链 | PlatformIO（推荐）或 Arduino IDE 2.x |

## 2. 用 PlatformIO 烧录

```bash
git clone https://github.com/LinuxRedchen/RC_Board.git
cd RC_Board/ESP32/ESP32RC-V1.2/firmware/examples/io_test
pio run            # 编译
pio run -t upload  # 烧录
pio device monitor # 串口监视，115200
```

`platformio.ini` 默认按 **ESP32-S3** 配置；若确认主控为其它型号，改 `board =` 一行即可。

## 3. 用 Arduino IDE 烧录

1. 开发板管理器安装 `esp32` by Espressif。
2. 开发板选 `ESP32S3 Dev Module`。
3. `USB CDC On Boot` 选 **Disabled**（板载 `CH343P` 走 UART0，不是原生 USB CDC）。
4. 端口选择出现的 COM 口，上传。

## 4. 进不了下载模式怎么办

ESP32 需要 `GPIO0` 在复位瞬间为低：

1. 按住 `BOOT`（`SW3`）。
2. 插入 USB 或按一下 `EN1` 复位。
3. 松开 `BOOT`，此时应出现可烧录的串口。
4. 若一直失败：检查 USB 线是否为**数据线**（很多 Type-C 线只有供电），再检查 `CHIP_PU` 是否被外部电路拉住。

## 5. 例程 `io_test` 做什么

1. 串口打印芯片型号、Flash、PSRAM、MAC；
2. 扫描 I²C 总线（`H9`：`IO3`/`IO7`），打印挂载设备地址；
3. 读 4 个用户键（`IO4`/`IO5`/`IO6`/`IO14`）与 BOOT 键状态；
4. 可选：对 `U20` 排针 GPIO 依次翻转（默认关闭，在 `board_pins.h` 打开 `TEST_HEADER_GPIO`）。

> 首次上电建议只看串口输出，不要接舵机和电池，用 USB 供电即可。

## 6. 常见问题

| 现象 | 排查 |
| --- | --- |
| 电脑无串口 | 换数据线；装 CH343 驱动；查 `U1` 是否虚焊；确认 `SW9` 位置 |
| 烧录报 `Failed to connect` | 手动进下载模式；`upload_speed` 降到 115200 |
| 只接电池不工作 | `IP5306` 需要按 `SW6` 唤醒；测 `VBAT` 与 `VOUT5V` |
| 上电即复位循环 | `3V3_ESP32` 带载不足；查 `Q1`/`D5` 路径；测 3V3 纹波 |
| 舵机抖动导致主控重启 | 舵机接 `DC+5V`/`PGND`，别接 `VOUT5V`；检查 `R30 0 Ω` 单点接地 |
| 隔离口没反应 | `STEERIO/RELAYIO` 是光耦 5V 输出，不能直读；确认负载有下拉 |
