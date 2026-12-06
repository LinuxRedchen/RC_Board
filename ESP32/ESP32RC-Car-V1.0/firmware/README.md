# 固件

当前只提供一个引脚自检例程 `pinout_test`，用来验证新板的基本功能：供电、串口、OLED 的 I²C 总线、板载 IMU、按键、编码器、循迹输入。

```
firmware/
└── examples/
    └── pinout_test/
        ├── platformio.ini
        ├── include/
        │   └── board_pins.h   ← 全部引脚宏，与网络表一一对应
        └── src/
            └── main.cpp
```

## 使用

```bash
cd examples/pinout_test
pio run -t upload
pio device monitor          # 115200
```

Arduino IDE 用户：把 `include/board_pins.h` 和 `src/main.cpp` 复制进同一个 sketch 目录，开发板选 **ESP32S3 Dev Module**，Flash Size 16 MB、PSRAM 「OPI PSRAM」。

## 自检输出长什么样

```
========================================
  TianGong XinRui  ESP32RC Car  V1.0
========================================
Chip    : ESP32-S3  rev 0
Cores   : 2 @ 240 MHz
Flash   : 16384 KB
PSRAM   : 8192 KB
MAC     : ...
[I2C] SDA=11 SCL=10，开始扫描…
       0x3C 在线  ← 板载 OLED
[I2C] 共 1 个设备
[IMU] WHO_AM_I = 0x6B  ← LSM6DSR，正常
[按键] BOOT=0 K1=0 K2=0 K3=0 K4=0
[编码器] E1A=1 E1B=1 E2A=1 E2B=1
[循迹 P1] IO12=1 IO35=1 IO36=1 IO37=1 IO38=1 IO45=1
[电机] TEST_MOTOR_SPIN 未开启，跳过
[舵机] TEST_SERVO_SWEEP 未开启，跳过
[OK] 自检完成，进入主循环
```

## 两个测试宏

都在 `include/board_pins.h` 末尾，**默认关闭**。

| 宏 | 作用 | 风险 |
| --- | --- | --- |
| `TEST_MOTOR_SPIN` | M1/M2 依次正转 / 反转 / 刹车各 1 s | **必须把车架空**，轮子着地会直接窜出去 |
| `TEST_SERVO_SWEEP` | H6/H7 输出 0° → 90° → 180° 循环 | 舵机堵转电流大，机械行程要先放开 |

也可以在 `platformio.ini` 的 `build_flags` 里加 `-DTEST_MOTOR_SPIN`，效果一样。

## 几个必须知道的坑

- **`PIN_PAD_EN`（IO8）默认输出低**，即 USB-A 手柄口不供电。要用手柄接收器时把它拉高，空载长期使能会让 `U9` 发热。
- **编码器供电靠 H8 跳线选择**（3.3 V / 5 V）。选 5 V 时编码器输出也可能到 5 V，板上没有电平转换，建议先用 3.3 V 档跑通再决定。
- **H4/H5 丝印是逆序的**：`MA1` 印在 6 脚。插电机线前对照插座缺口，别按丝印从左往右插（见 [`../docs/pinout.md`](../docs/pinout.md) 第 2 节）。
- **`H3` 与 `U12` 共用一组 SPI**：插了外接陀螺仪模块就把板载 IMU 的 CS 让出来，两个同时接会抢片选，`WHO_AM_I` 会读到 `0x00` 或 `0xFF`。
- **5 颗指示灯都是纯硬件取样**，不接 GPIO，代码里没有可点的状态灯。
- 电机 PWM 走 `LEDC`，20 kHz 超出人耳，频率别往下调太多，否则会有啸叫。
- 固件采用 MIT 许可（见仓库根目录 [`LICENSE-CODE`](../../../LICENSE-CODE)）。
