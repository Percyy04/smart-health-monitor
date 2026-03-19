#include "display.h"
#include "config.h"
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

static LiquidCrystal_I2C lcd(LCD_I2C_ADDR, LCD_COLS, LCD_ROWS);
static RTC_DS1307         rtc;

// ────────────────────────────────────────────────────────────
void displayInit() {
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print(F("Health Monitor  "));
    lcd.setCursor(0, 1);
    lcd.print(F("Initializing... "));

    if (!rtc.begin()) {
        Serial.println(F("[WARN] RTC not found"));
    } else if (!rtc.isrunning()) {
        rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
        Serial.println(F("[RTC] Time set to compile time"));
    }
    Serial.println(F("[OK] Display ready"));
}

// ────────────────────────────────────────────────────────────
//  Helper: lấy chuỗi HH:MM:SS từ RTC
// ────────────────────────────────────────────────────────────
static String getTimeString() {
    DateTime now = rtc.now();
    char buf[9];
    sprintf(buf, "%02d:%02d:%02d", now.hour(), now.minute(), now.second());
    return String(buf);
}

// ────────────────────────────────────────────────────────────
//  Cập nhật LCD theo trạng thái
// ────────────────────────────────────────────────────────────
void updateLCD(const HealthData &data, const AlertResult &alert) {
    lcd.clear();

    // ── Chưa đặt ngón tay ──
    if (!data.fingerDetected) {
        lcd.setCursor(0, 0);
        lcd.print(F("Dat ngon tay len"));
        lcd.setCursor(0, 1);
        lcd.print(F("cam bien...     "));
        return;
    }

    // ── Đang có cảnh báo ──
    if (alert.triggered) {
        // Dòng 1: "! ALERT T:xx.xC"
        lcd.setCursor(0, 0);
        lcd.print(F("! ALERT T:"));
        lcd.print(data.temperature, 1);
        lcd.print(F("C"));

        // Dòng 2: "HR:xxx SpO2:xx%"
        lcd.setCursor(0, 1);
        lcd.print(F("HR:"));
        lcd.print((int)data.heartRate);
        lcd.print(F(" SpO2:"));
        lcd.print((int)data.spO2);
        lcd.print(F("%"));
        return;
    }

    // ── Bình thường ──
    // Dòng 1: "HR:xxx SpO2:xx%"
    lcd.setCursor(0, 0);
    lcd.print(F("HR:"));
    lcd.print((int)data.heartRate);
    lcd.print(F("bpm SpO2:"));
    lcd.print((int)data.spO2);
    lcd.print(F("%"));

    // Dòng 2: "T:xx.xC HH:MM:SS"
    lcd.setCursor(0, 1);
    lcd.print(F("T:"));
    lcd.print(data.temperature, 1);
    lcd.print(F("C "));
    lcd.print(getTimeString());
}
