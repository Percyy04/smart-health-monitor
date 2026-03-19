#pragma once
#include <Arduino.h>
#include "sensors.h"

// ── Kết quả kiểm tra ngưỡng ────────────────────────────────
struct AlertResult {
    bool   triggered;    // có cảnh báo không
    String message;      // mô tả chi tiết
};

void    alertInit();
AlertResult checkThresholds(const HealthData &data);
void    triggerAlert(const AlertResult &alert);
void    handleBuzzer();       // gọi trong loop() để tắt buzzer đúng giờ
