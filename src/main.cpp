#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Wire.h>

#include "config.h"
#include "sensors.h"
#include "alert.h"
#include "display.h"

// ── Trạng thái toàn cục ────────────────────────────────────
static HealthData  healthData  = {};
static AlertResult alertResult = {};

// ── Blynk Timer ────────────────────────────────────────────
BlynkTimer blynkTimer;

// ────────────────────────────────────────────────────────────
//  Đọc tất cả sensor + kiểm tra ngưỡng
// ────────────────────────────────────────────────────────────
void taskReadSensors() {
    readMAX30102(healthData);
    readLM35(healthData);
    alertResult = checkThresholds(healthData);
    if (alertResult.triggered) {
        triggerAlert(alertResult);
    }
}

// ────────────────────────────────────────────────────────────
//  Gửi dữ liệu lên Blynk
// ────────────────────────────────────────────────────────────
void taskSendBlynk() {
    if (!Blynk.connected()) return;

    Blynk.virtualWrite(VPIN_HEART_RATE,  healthData.heartRate);
    Blynk.virtualWrite(VPIN_SPO2,        healthData.spO2);
    Blynk.virtualWrite(VPIN_TEMPERATURE, healthData.temperature);

    if (!alertResult.triggered) {
        Blynk.virtualWrite(VPIN_STATUS, "Normal");
    }

    Serial.printf("[Blynk] HR:%.0f | SpO2:%.1f%% | Temp:%.1fC\n",
                  healthData.heartRate, healthData.spO2, healthData.temperature);
}

// ────────────────────────────────────────────────────────────
//  Cập nhật LCD
// ────────────────────────────────────────────────────────────
void taskUpdateLCD() {
    updateLCD(healthData, alertResult);
}

// ════════════════════════════════════════════════════════════
//  SETUP
// ════════════════════════════════════════════════════════════
void setup() {
    Serial.begin(115200);
    Serial.println(F("\n============================="));
    Serial.println(F("  Smart Health Monitor v1.0  "));
    Serial.println(F("============================="));

    Wire.begin();

    // ── Khởi tạo màn hình trước để hiển thị trạng thái boot ──
    displayInit();

    // ── Khởi tạo alert (buzzer pin) ──
    alertInit();

    // ── Khởi tạo sensor ──
    if (!sensorsInit()) {
        // Hiển thị lỗi rồi dừng
        while (true) delay(1000);
    }

    // ── Kết nối WiFi + Blynk ──
    Serial.printf("[WiFi] Connecting to %s...\n", WIFI_SSID);
    Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);
    Serial.println(F("[OK] Blynk connected"));

    // ── Đăng ký timer tasks ──
    blynkTimer.setInterval(SENSOR_INTERVAL, taskReadSensors);
    blynkTimer.setInterval(BLYNK_INTERVAL,  taskSendBlynk);
    blynkTimer.setInterval(LCD_INTERVAL,    taskUpdateLCD);

    Serial.println(F("[OK] Setup complete — monitoring started\n"));
}

// ════════════════════════════════════════════════════════════
//  LOOP
// ════════════════════════════════════════════════════════════
void loop() {
    Blynk.run();
    blynkTimer.run();
    handleBuzzer();   // kiểm tra và tắt buzzer nếu hết thời gian
}
