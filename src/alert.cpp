#include "alert.h"
#include "config.h"
#include <BlynkSimpleEsp8266.h>

static unsigned long buzzerStartTime = 0;
static bool          buzzerOn        = false;

// ────────────────────────────────────────────────────────────
void alertInit() {
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, LOW);
}

// ────────────────────────────────────────────────────────────
//  Kiểm tra từng ngưỡng, trả về AlertResult
// ────────────────────────────────────────────────────────────
AlertResult checkThresholds(const HealthData &data) {
    AlertResult result = { false, "" };

    if (!data.fingerDetected || !data.valid) return result;

    if (data.heartRate > 0 && data.heartRate < HR_MIN) {
        result.triggered = true;
        result.message  += "Nhip tim thap: " + String((int)data.heartRate) + "bpm! ";
    }
    if (data.heartRate > HR_MAX) {
        result.triggered = true;
        result.message  += "Nhip tim cao: " + String((int)data.heartRate) + "bpm! ";
    }
    if (data.spO2 > 0 && data.spO2 < SPO2_MIN) {
        result.triggered = true;
        result.message  += "SpO2 thap: " + String(data.spO2, 1) + "%! ";
    }
    if (data.temperature > 0 && data.temperature < TEMP_MIN) {
        result.triggered = true;
        result.message  += "Than nhiet thap: " + String(data.temperature, 1) + "C! ";
    }
    if (data.temperature > TEMP_MAX) {
        result.triggered = true;
        result.message  += "Sot: " + String(data.temperature, 1) + "C! ";
    }

    return result;
}

// ────────────────────────────────────────────────────────────
//  Kích hoạt cảnh báo: buzzer + Blynk
// ────────────────────────────────────────────────────────────
void triggerAlert(const AlertResult &alert) {
    if (!alert.triggered) return;

    Serial.println("[ALERT] " + alert.message);

    // 1) Buzzer
    digitalWrite(BUZZER_PIN, HIGH);
    buzzerOn        = true;
    buzzerStartTime = millis();

    // 2) Blynk — ghi lên V3 (status) + gửi event notification
    Blynk.virtualWrite(VPIN_STATUS, "! " + alert.message);
    Blynk.logEvent("health_alert", alert.message);
}

// ────────────────────────────────────────────────────────────
//  Gọi trong loop() — tắt buzzer sau BUZZER_DURATION
// ────────────────────────────────────────────────────────────
void handleBuzzer() {
    if (buzzerOn && (millis() - buzzerStartTime >= BUZZER_DURATION)) {
        digitalWrite(BUZZER_PIN, LOW);
        buzzerOn = false;
    }
}
