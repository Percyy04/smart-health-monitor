#pragma once

// ============================================================
//  CONFIG — Chỉnh sửa các giá trị này trước khi nạp code
// ============================================================

// ── Blynk ──────────────────────────────────────────────────
#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Health Monitor"
#define BLYNK_AUTH_TOKEN    "YOUR_AUTH_TOKEN"

// ── WiFi ───────────────────────────────────────────────────
#define WIFI_SSID  "YOUR_WIFI_SSID"
#define WIFI_PASS  "YOUR_WIFI_PASSWORD"

// ── Blynk Virtual Pins ─────────────────────────────────────
#define VPIN_HEART_RATE   V0   // Heart Rate (bpm)
#define VPIN_SPO2         V1   // SpO2 (%)
#define VPIN_TEMPERATURE  V2   // Nhiệt độ (°C)
#define VPIN_STATUS       V3   // Trạng thái / cảnh báo

// ── Ngưỡng cảnh báo ────────────────────────────────────────
#define HR_MIN        50      // bpm — nhịp tim quá chậm
#define HR_MAX       120      // bpm — nhịp tim quá nhanh
#define SPO2_MIN      95.0f   // %   — SpO2 nguy hiểm
#define TEMP_MIN      35.0f   // °C  — thân nhiệt quá thấp
#define TEMP_MAX      37.5f   // °C  — sốt (> 37.5°C)

// ── Chân phần cứng ─────────────────────────────────────────
#define BUZZER_PIN    D8      // Piezo speaker
#define LM35_PIN      A0      // LM35 analog output

// ── Địa chỉ I2C ────────────────────────────────────────────
#define LCD_I2C_ADDR  0x27   // LCM1602 IIC (PCF8574)
#define LCD_COLS      16
#define LCD_ROWS       2

// ── Timing (ms) ────────────────────────────────────────────
#define SENSOR_INTERVAL   2000UL   // đọc sensor mỗi 2 giây
#define BLYNK_INTERVAL    5000UL   // gửi Blynk mỗi 5 giây
#define LCD_INTERVAL      1000UL   // cập nhật LCD mỗi 1 giây
#define BUZZER_DURATION   3000UL   // buzzer kêu 3 giây

// ── MAX30102 ────────────────────────────────────────────────
#define FINGER_IR_THRESHOLD  50000L  // IR > giá trị này = có ngón tay
#define HR_RATE_SIZE         4       // số mẫu tính trung bình nhịp tim
