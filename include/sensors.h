#pragma once
#include <Arduino.h>

// ── Dữ liệu đọc được từ sensor ─────────────────────────────
struct HealthData {
    float heartRate;       // bpm
    float spO2;            // %
    float temperature;     // °C
    bool  fingerDetected;  // có ngón tay trên MAX30102 không
    bool  valid;           // dữ liệu hợp lệ chưa
};

// ── Hàm khởi tạo ───────────────────────────────────────────
bool sensorsInit();

// ── Hàm đọc sensor ─────────────────────────────────────────
void readMAX30102(HealthData &data);
void readLM35(HealthData &data);

// ── Nội bộ ─────────────────────────────────────────────────
float estimateSpO2(long red, long ir);
