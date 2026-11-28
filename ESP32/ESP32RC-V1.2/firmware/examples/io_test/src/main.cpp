/**
 * 天工芯锐 ESP32 RC 一代 V1.2 — 上电自检例程
 *
 * 1. 打印芯片 / Flash / PSRAM / MAC
 * 2. 扫描 I²C 总线（H9：IO3 / IO7）
 * 3. 读按键状态（BOOT、K1–K4）
 * 4. 可选：翻转 U20 排针 GPIO（TEST_HEADER_GPIO）
 *
 * 编译: pio run
 * 烧录: pio run -t upload
 * 串口: pio device monitor  (115200)
 */
#include <Arduino.h>
#include <Wire.h>

#include "board_pins.h"

struct Button {
  const char *name;
  int8_t pin;
};

static const Button kButtons[] = {
    {"BOOT", PIN_BTN_BOOT},
    {"K1", PIN_BTN_K1},
    {"K2", PIN_BTN_K2},
    {"K3", PIN_BTN_K3},
    {"K4", PIN_BTN_K4},
};
static const uint8_t kButtonCount = sizeof(kButtons) / sizeof(kButtons[0]);

static void printBanner() {
  Serial.println();
  Serial.println(F("========================================"));
  Serial.println(F("  TianGong XinRui  ESP32 RC  V1.2"));
  Serial.println(F("========================================"));
  Serial.printf("Chip    : %s  rev %d\n", ESP.getChipModel(), ESP.getChipRevision());
  Serial.printf("Cores   : %d @ %u MHz\n", ESP.getChipCores(), (unsigned)getCpuFrequencyMhz());
  Serial.printf("Flash   : %u KB\n", (unsigned)(ESP.getFlashChipSize() / 1024));
  Serial.printf("PSRAM   : %u KB\n", (unsigned)(ESP.getPsramSize() / 1024));
  Serial.printf("FreeHeap: %u B\n", (unsigned)ESP.getFreeHeap());
  Serial.printf("MAC     : %04X%08X\n",
                (uint16_t)(ESP.getEfuseMac() >> 32),
                (uint32_t)(ESP.getEfuseMac() & 0xFFFFFFFF));
}

static void scanI2C() {
  if (PIN_I2C_SDA < 0 || PIN_I2C_SCL < 0) {
    Serial.println(F("[I2C] 未配置引脚，跳过"));
    return;
  }

  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  Serial.printf("[I2C] SDA=%d SCL=%d，开始扫描…\n", PIN_I2C_SDA, PIN_I2C_SCL);

  uint8_t found = 0;
  for (uint8_t addr = 1; addr < 127; ++addr) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf("       0x%02X 在线\n", addr);
      ++found;
    }
  }
  Serial.printf("[I2C] 共 %u 个设备%s\n", found, found ? "" : "（检查 H9 接线与 4.7k 上拉）");
}

static void initButtons() {
  for (uint8_t i = 0; i < kButtonCount; ++i) {
    pinMode(kButtons[i].pin, INPUT_PULLUP);
  }
}

static void reportButtons() {
  Serial.print(F("[按键] "));
  for (uint8_t i = 0; i < kButtonCount; ++i) {
    Serial.printf("%s=%d ", kButtons[i].name, digitalRead(kButtons[i].pin) == LOW ? 1 : 0);
  }
  Serial.println();
}

static void testHeaderGpio() {
#ifdef TEST_HEADER_GPIO
  Serial.println(F("[GPIO] 翻转 U20 全部引脚（500 ms/脚），Ctrl+C 断电退出"));

  for (uint8_t i = 0; i < HDR_U20_COUNT; ++i) {
    pinMode(HDR_U20[i], OUTPUT);
    digitalWrite(HDR_U20[i], LOW);
  }

  while (true) {
    for (uint8_t i = 0; i < HDR_U20_COUNT; ++i) {
      Serial.printf("       IO%d HIGH\n", HDR_U20[i]);
      digitalWrite(HDR_U20[i], HIGH);
      delay(500);
      digitalWrite(HDR_U20[i], LOW);
    }
  }
#else
  Serial.println(F("[GPIO] TEST_HEADER_GPIO 未开启，跳过"));
#endif
}

void setup() {
  Serial.begin(115200);
  delay(300);

  printBanner();
  scanI2C();

  initButtons();
  reportButtons();

  testHeaderGpio();

  Serial.println(F("[OK] 自检完成，进入主循环"));
}

void loop() {
  static uint32_t last = 0;
  if (millis() - last > 2000) {
    last = millis();
    Serial.printf("[心跳] %lus  heap=%u  ", (unsigned long)(millis() / 1000),
                  (unsigned)ESP.getFreeHeap());
    reportButtons();
  }
}
