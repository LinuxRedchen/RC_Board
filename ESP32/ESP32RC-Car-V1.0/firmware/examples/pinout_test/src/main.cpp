/**
 * 天工芯锐 ESP32RC Car V1.0 — 引脚自检例程
 *
 * 1. 打印芯片 / Flash / PSRAM / MAC
 * 2. 扫描 I²C 总线（IO10 / IO11，板载 OLED 应在 0x3C）
 * 3. 读板载 IMU 的 WHO_AM_I（LSM6DSR，期望 0x6B）
 * 4. 打印按键与编码器状态
 * 5. 可选：电机正反转（TEST_MOTOR_SPIN）、舵机扫角（TEST_SERVO_SWEEP）
 *
 * 编译: pio run
 * 烧录: pio run -t upload
 * 串口: pio device monitor  (115200)
 *
 * ⚠️ 默认不转电机、不驱动舵机。启用测试宏之前请把车架空。
 */
#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>

#include "board_pins.h"

#if __has_include(<esp_arduino_version.h>)
#include <esp_arduino_version.h>
#endif

struct NamedPin {
  const char *name;
  int8_t pin;
};

static const NamedPin kButtons[] = {
    {"BOOT", PIN_BTN_BOOT},
    {"K1", PIN_BTN_K1},
    {"K2", PIN_BTN_K2},
    {"K3", PIN_BTN_K3},
    {"K4", PIN_BTN_K4},
};
static const uint8_t kButtonCount = sizeof(kButtons) / sizeof(kButtons[0]);

static const NamedPin kEncoders[] = {
    {"E1A", PIN_ENC1_A},
    {"E1B", PIN_ENC1_B},
    {"E2A", PIN_ENC2_A},
    {"E2B", PIN_ENC2_B},
};
static const uint8_t kEncoderCount = sizeof(kEncoders) / sizeof(kEncoders[0]);

/* ---------------- PWM 兼容层：Arduino-ESP32 2.x / 3.x API 不同 ---------------- */
static void pwmSetup(int pin, uint32_t freq, uint8_t bits) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(pin, freq, bits);
#else
  static uint8_t nextChannel = 0;
  const uint8_t ch = nextChannel++;
  ledcSetup(ch, freq, bits);
  ledcAttachPin(pin, ch);
#endif
}

static void pwmWrite(int pin, uint32_t duty) {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(pin, duty);
#else
  /* 2.x 需要通道号，这里按引脚顺序反推：Motor A/B 与舵机固定占 0..3 */
  uint8_t ch = 0;
  switch (pin) {
    case PIN_M1_PWM1: ch = 0; break;
    case PIN_M1_PWM2: ch = 1; break;
    case PIN_M2_PWM1: ch = 2; break;
    case PIN_M2_PWM2: ch = 3; break;
    case PIN_SERVO1:  ch = 4; break;
    case PIN_SERVO2:  ch = 5; break;
    default: return;
  }
  ledcWrite(ch, duty);
#endif
}

/* ---------------- 自检 ---------------- */
static void printBanner() {
  Serial.println();
  Serial.println(F("========================================"));
  Serial.println(F("  TianGong XinRui  ESP32RC Car  V1.0"));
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
  Wire.begin(PIN_OLED_SDA, PIN_OLED_SCL);
  Serial.printf("[I2C] SDA=%d SCL=%d，开始扫描…\n", PIN_OLED_SDA, PIN_OLED_SCL);

  uint8_t found = 0;
  for (uint8_t addr = 1; addr < 127; ++addr) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf("       0x%02X 在线%s\n", addr, addr == 0x3C ? "  ← 板载 OLED" : "");
      ++found;
    }
  }
  Serial.printf("[I2C] 共 %u 个设备%s\n", found, found ? "" : "（检查 U16 是否焊好）");
}

static void readImuWhoAmI() {
  SPI.begin(PIN_IMU_SCK, PIN_IMU_MISO, PIN_IMU_MOSI, PIN_IMU_CS);
  pinMode(PIN_IMU_CS, OUTPUT);
  digitalWrite(PIN_IMU_CS, HIGH);

  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE3));
  digitalWrite(PIN_IMU_CS, LOW);
  SPI.transfer(0x8F);                    // 0x0F | 0x80 = 读 WHO_AM_I
  const uint8_t who = SPI.transfer(0x00);
  digitalWrite(PIN_IMU_CS, HIGH);
  SPI.endTransaction();

  Serial.printf("[IMU] WHO_AM_I = 0x%02X", who);
  if (who == 0x6B) {
    Serial.println(F("  ← LSM6DSR，正常"));
  } else {
    Serial.println(F("  ← 期望 0x6B，检查 U12 焊接与 H3 是否插了外接模块"));
  }

  pinMode(PIN_IMU_INT1, INPUT);
}

static void initInputs() {
  for (uint8_t i = 0; i < kButtonCount; ++i) {
    pinMode(kButtons[i].pin, INPUT_PULLUP);
  }
  /* H4/H5 编码器多为开漏输出，靠内部上拉；若计数丢脉冲，外部加 4.7k 到 3V3 */
  for (uint8_t i = 0; i < kEncoderCount; ++i) {
    pinMode(kEncoders[i].pin, INPUT_PULLUP);
  }
  for (uint8_t i = 0; i < TRACK_P1_COUNT; ++i) {
    pinMode(TRACK_P1[i], INPUT);
  }
  pinMode(PIN_IR_RX, INPUT);
  pinMode(PIN_IR_TX, OUTPUT);
  digitalWrite(PIN_IR_TX, LOW);

  /* 手柄口 5 V 默认关掉，需要时再拉高，避免空载发热 */
  pinMode(PIN_PAD_EN, OUTPUT);
  digitalWrite(PIN_PAD_EN, LOW);
}

static void reportButtons() {
  Serial.print(F("[按键] "));
  for (uint8_t i = 0; i < kButtonCount; ++i) {
    Serial.printf("%s=%d ", kButtons[i].name, digitalRead(kButtons[i].pin) == LOW ? 1 : 0);
  }
  Serial.println();
}

static void reportEncoders() {
  Serial.print(F("[编码器] "));
  for (uint8_t i = 0; i < kEncoderCount; ++i) {
    Serial.printf("%s=%d ", kEncoders[i].name, digitalRead(kEncoders[i].pin) == HIGH ? 1 : 0);
  }
  Serial.println();
}

static void reportTracking() {
  Serial.print(F("[循迹 P1] "));
  for (uint8_t i = 0; i < TRACK_P1_COUNT; ++i) {
    Serial.printf("IO%d=%d ", TRACK_P1[i], digitalRead(TRACK_P1[i]));
  }
  Serial.println();
}

static void testMotors() {
#ifdef TEST_MOTOR_SPIN
  Serial.println(F("[电机] 正转 / 反转 / 刹车，各 1 s —— 车必须架空！"));

  pwmSetup(PIN_M1_PWM1, 20000, 8);
  pwmSetup(PIN_M1_PWM2, 20000, 8);
  pwmSetup(PIN_M2_PWM1, 20000, 8);
  pwmSetup(PIN_M2_PWM2, 20000, 8);

  const int pins[4] = {PIN_M1_PWM1, PIN_M1_PWM2, PIN_M2_PWM1, PIN_M2_PWM2};

  /* 正转：IN1 = duty，IN2 = 0 */
  for (uint8_t i = 0; i < 4; i += 2) {
    pwmWrite(pins[i], 160);
    pwmWrite(pins[i + 1], 0);
  }
  Serial.println(F("       M1/M2 正转"));
  delay(1000);

  /* 反转：IN1 = 0，IN2 = duty */
  for (uint8_t i = 0; i < 4; i += 2) {
    pwmWrite(pins[i], 0);
    pwmWrite(pins[i + 1], 160);
  }
  Serial.println(F("       M1/M2 反转"));
  delay(1000);

  /* 刹车：两脚同时拉高（AT8236 的 brake 模式） */
  for (uint8_t i = 0; i < 4; ++i) {
    pwmWrite(pins[i], 255);
  }
  Serial.println(F("       M1/M2 刹车"));
  delay(1000);

  /* 惰行 */
  for (uint8_t i = 0; i < 4; ++i) {
    pwmWrite(pins[i], 0);
  }
  Serial.println(F("       M1/M2 停止"));
#else
  Serial.println(F("[电机] TEST_MOTOR_SPIN 未开启，跳过"));
#endif
}

static void testServos() {
#ifdef TEST_SERVO_SWEEP
  Serial.println(F("[舵机] 0° → 90° → 180° 循环，Ctrl+C 断电退出"));

  pwmSetup(PIN_SERVO1, 50, 16);
  pwmSetup(PIN_SERVO2, 50, 16);

  /* 50 Hz / 16 bit：1 ms ≈ 3277，1.5 ms ≈ 4915，2 ms ≈ 6554 */
  const uint32_t widths[3] = {3277, 4915, 6554};
  const char *labels[3] = {"0°", "90°", "180°"};

  while (true) {
    for (uint8_t w = 0; w < 3; ++w) {
      Serial.printf("       %s (%lu)\n", labels[w], (unsigned long)widths[w]);
      pwmWrite(PIN_SERVO1, widths[w]);
      pwmWrite(PIN_SERVO2, widths[w]);
      delay(600);
    }
  }
#else
  Serial.println(F("[舵机] TEST_SERVO_SWEEP 未开启，跳过"));
#endif
}

void setup() {
  Serial.begin(115200);
  delay(300);

  printBanner();
  initInputs();
  scanI2C();
  readImuWhoAmI();

  reportButtons();
  reportEncoders();
  reportTracking();

  testMotors();
  testServos();

  Serial.println(F("[OK] 自检完成，进入主循环"));
}

void loop() {
  static uint32_t last = 0;
  if (millis() - last > 2000) {
    last = millis();
    Serial.printf("[心跳] %lus  heap=%u  ", (unsigned long)(millis() / 1000),
                  (unsigned)ESP.getFreeHeap());
    reportButtons();
    reportEncoders();
  }
}
