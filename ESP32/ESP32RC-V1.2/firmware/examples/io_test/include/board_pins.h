/**
 * board_pins.h — 天工芯锐 ESP32 RC 一代 V1.2 引脚映射
 *
 * 数据来源：原理图 SCH_Schematic1（2026-11-27）+ PCB 丝印核对。
 * 逐脚说明见 docs/pinout.md。
 *
 * 标记：
 *   [OK]   原理图确认
 *   [推定] 由丝印逆序推定，实测确认后可去掉注释
 *   [隔离] 经光耦输出 5V，不能当普通 GPIO 用
 */
#pragma once

#include <stdint.h>

/* ---------------- I²C（H9：陀螺仪接口）[推定] ---------------- */
#define PIN_I2C_SDA   3    // H9-5
#define PIN_I2C_SCL   7    // H9-6

/* ---------------- SPI 屏（H3）[OK 网络 / 推定信号名] ---------------- */
#define PIN_LCD_SCLK 12    // H3-3 屏 SCL
#define PIN_LCD_MOSI 11    // H3-4 屏 SDA
#define PIN_LCD_RST   8    // H3-5 屏 RST
#define PIN_LCD_DC    9    // H3-6 屏 DC
#define PIN_LCD_CS   10    // H3-7 屏 CS
#define PIN_LCD_BLK   7    // H3-8 屏背光  ⚠️ 与 I²C SCL 同脚，二选一

/* ---------------- 功能接口 [OK] ---------------- */
#define PIN_FIRE      1    // U4-4   FIRE_IO   火焰（3V3 供电）
#define PIN_SOIL     12    // U7-4   SOIL_IO   土壤（3V3 供电）
#define PIN_DHT11    15    // U9-2   DHT11_IO  温湿度（3V3 供电）
#define PIN_EXTRA    16    // U10-4  EXTRAIO   扩展（3V3 供电）
#define PIN_DEV1      6    // U14-2  DEV1_IO   设备 1（DC+5V）
#define PIN_DEV2     11    // U16-2  DEV2_IO   设备 2（DC+5V）

/* ---------------- 隔离输出（EL3H7C 光耦，5V 侧） ---------------- */
/* 原理图两处标注不一致：光耦 LED 侧 IO1/IO2，等价表 STEERIO↔IO17、RELAYIO↔IO21。
 * 未实测前不要启用，避免误判。确认后把 -1 改成真实 GPIO。 */
#define PIN_STEER    -1    // U11-3  STEERIO
#define PIN_RELAY    -1    // H1-2   RELAYIO

/* ---------------- 按键 [OK]（低电平有效，板载 10k 上拉） ---------------- */
#define PIN_BTN_BOOT  0    // SW3  BOOT
#define PIN_BTN_K1    5    // SW4
#define PIN_BTN_K2    6    // SW5   ⚠️ 与 DEV1_IO 同脚
#define PIN_BTN_K3   14    // SW7
#define PIN_BTN_K4    4    // SW8

/* ---------------- 扩展排针（丝印已印 GPIO 号） ---------------- */
/* U20：1×12，全部可用于输出测试 */
static const int8_t HDR_U20[] = {3, 46, 9, 10, 11, 12, 13, 14, 21, 47, 48, 45};
static const uint8_t HDR_U20_COUNT = sizeof(HDR_U20) / sizeof(HDR_U20[0]);

/* U21：1×11；U13：1×11（U13 末位是 IO0，勿拉低） */
static const int8_t HDR_U21[] = {4, 5, 6, 7, 15, 16, 17, 18, 8, 19, 20};
static const uint8_t HDR_U21_COUNT = sizeof(HDR_U21) / sizeof(HDR_U21[0]);

/* ---------------- 测试开关 ---------------- */
/* 打开后对 U20 全部 GPIO 做方波翻转；接外设时务必关闭 */
// #define TEST_HEADER_GPIO
