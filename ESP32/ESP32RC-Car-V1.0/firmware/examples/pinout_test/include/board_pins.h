/**
 * board_pins.h — 天工芯锐 ESP32RC Car V1.0 引脚映射
 *
 * 数据来源：工程文件网络表（hardware/bom/netlist-ESP32RC-Car-V1.0.csv）
 * 逐脚说明见 docs/pinout.md。
 *
 * 标记：
 *   [OK]   网络表直接确认
 *   [注意] 有共享 / 冲突 / 电平风险，用之前先看注释
 */
#pragma once

#include <stdint.h>

/* ---------------- 主控 U5 · ESP32-S3-WROOM-1-N16R8 ---------------- */
#define PIN_UART_TX   43   // [OK] U0TXD → U8 RXD
#define PIN_UART_RX   44   // [OK] U0RXD ← U8 TXD

/* ---------------- 板载 IMU U12 · LSM6DSRTR（SPI）[OK] ---------------- */
#define PIN_IMU_SCK   15   // IMU_SCL
#define PIN_IMU_MOSI  16   // IMU_SDA
#define PIN_IMU_MISO  17   // IMU_SDO
#define PIN_IMU_CS    18   // IMU_CS
#define PIN_IMU_INT1   9   // IMU_INT1

/* ---------------- 板载 OLED U16 · HS96L03W2C08（I²C）[OK] ---------------- */
#define PIN_OLED_SCL  10   // OLED_SCK  → 一般地址 0x3C
#define PIN_OLED_SDA  11   // OLED_SDA

/* ---------------- 电机驱动 U15 → U10 / U11（AT8236）[OK] ---------------- */
#define PIN_M1_PWM1    1   // MOTORA → U10 IN1
#define PIN_M1_PWM2    2   // MOTORA → U10 IN2
#define PIN_M2_PWM1   41   // MOTORB → U11 IN1
#define PIN_M2_PWM2   42   // MOTORB → U11 IN2

/* ---------------- 编码器 [OK] ---------------- */
/* ⚠️ H8 跳线决定编码器供电：短接 1-2 = 3.3 V，短接 2-3 = 5 V。
 * 若选 5 V，编码器输出理论上也是 5 V，直连 3.3 V GPIO 有风险
 * （板上未加电平转换），建议先用 3.3 V 档。 */
#define PIN_ENC1_A    40   // H4-4  E1A
#define PIN_ENC1_B    39   // H4-3  E1B
#define PIN_ENC2_A    48   // H5-4  E2A
#define PIN_ENC2_B    47   // H5-3  E2B

/* ---------------- 舵机（独立 STEER_5V 供电）[OK] ---------------- */
#define PIN_SERVO1    21   // H6-3  STEER1IO
#define PIN_SERVO2    14   // H7-3  STEER2IO

/* ---------------- 循迹模块 P1（8P）[OK] ---------------- */
/* P1-7 = DGND、P1-8 = VCC_5V，信号 6 路都是直连 GPIO */
static const int8_t TRACK_P1[] = {12, 35, 36, 37, 38, 45};
static const uint8_t TRACK_P1_COUNT = sizeof(TRACK_P1) / sizeof(TRACK_P1[0]);

/* ---------------- 红外收发 H2（4P）[OK] ---------------- */
#define PIN_IR_RX      3   // H2-3
#define PIN_IR_TX     13   // H2-4

/* ---------------- USB-A 手柄口供电使能（U9 SY6280）[OK] ---------------- */
#define PIN_PAD_EN     8   // 高有效；USB3 的 5 V 由它开关

/* ---------------- 按键 [OK]（按下接 DGND，靠内部上拉） ---------------- */
#define PIN_BTN_BOOT   0   // SW3 BOOT（拉低进下载模式）
#define PIN_BTN_K1     4   // SW4
#define PIN_BTN_K2     5   // SW7
#define PIN_BTN_K3     6   // SW8
#define PIN_BTN_K4     7   // SW5

/* ---------------- 测试点 ---------------- */
#define PIN_TP1       46   // TP1，仅调试用

/* ---------------- 测试开关 ---------------- */
/* 打开后让 M1/M2 依次正转、反转、刹车各 1 s。
 * ⚠️ 电机必须架空！轮子落地会直接窜出去。 */
// #define TEST_MOTOR_SPIN

/* 打开后 H6/H7 输出 1 ms / 1.5 ms / 2 ms 脉宽循环（0° / 90° / 180°）。
 * ⚠️ 接舵机前确认舵机是 5 V 供电型号，且机械行程允许。 */
// #define TEST_SERVO_SWEEP
