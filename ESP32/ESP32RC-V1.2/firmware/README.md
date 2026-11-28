# 固件

当前仅提供一个上电自检例程，用于验证新板（供电、串口、I2C、GPIO 排针）是否正常。

```
firmware/
└── examples/
    └── io_test/
        ├── platformio.ini
        ├── include/
        │   └── board_pins.h   ← 引脚映射，需按原理图回填
        └── src/
            └── main.cpp
```

## 使用

```bash
cd examples/io_test
pio run -t upload
pio device monitor
```

## 说明

- `board_pins.h` 已按原理图填好：I²C `IO3/IO7`、屏口 `H3`、8 个功能口、4 个用户键。
- 仅 `PIN_STEER` / `PIN_RELAY` 仍为 `-1`——原理图里这两个信号的光耦输入脚有冲突标注，
  实测确认后再填（见 `docs/pinout.md` 第 4 节）。
- 注意 `PIN_BTN_K2` 与 `PIN_DEV1` 都是 `IO6`，插 DEV1 设备时按键会跟着跳。
- 想验证排针焊接质量：取消 `board_pins.h` 末尾 `// #define TEST_HEADER_GPIO` 的注释，
  用示波器或 LED 逐脚点检 `U20`。**接外设时请务必关掉**。
- 固件采用 MIT 许可（见仓库根目录 [`LICENSE-CODE`](../../../LICENSE-CODE)）。
