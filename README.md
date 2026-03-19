# Smart Health Monitor — PlatformIO Project

## Cấu trúc thư mục
```
smart_health_monitor/
├── platformio.ini        ← cấu hình board + thư viện
├── include/
│   ├── config.h          ← WiFi, Blynk token, ngưỡng, pin
│   ├── sensors.h
│   ├── alert.h
│   └── display.h
└── src/
    ├── main.cpp          ← setup() + loop()
    ├── sensors.cpp       ← MAX30102 + LM35
    ├── alert.cpp         ← kiểm tra ngưỡng + buzzer + Blynk alert
    └── display.cpp       ← LCD + RTC
```

## Bước cài đặt

### 1. Cài VS Code Extension
- Mở VS Code → Extensions → tìm **PlatformIO IDE** → Install

### 2. Mở project
- File → Open Folder → chọn thư mục `smart_health_monitor`

### 3. Điền thông tin vào `include/config.h`
```cpp
#define BLYNK_TEMPLATE_ID   "TMxxxxxxxx"
#define BLYNK_AUTH_TOKEN    "xxxxxxxxxxxxxxxxxxxx"
#define WIFI_SSID           "Ten_WiFi"
#define WIFI_PASS           "Mat_khau_WiFi"
```

### 4. Cài Blynk app
1. Tải **Blynk IoT** (không phải Blynk Legacy)
2. Tạo Template mới → tên: *Smart Health Monitor*
3. Tạo Datastreams:
   | Virtual Pin | Tên         | Kiểu  | Unit |
   |-------------|-------------|-------|------|
   | V0          | Heart Rate  | Float | bpm  |
   | V1          | SpO2        | Float | %    |
   | V2          | Temperature | Float | °C   |
   | V3          | Status      | String|      |
4. Tạo Event: tên `health_alert`, bật Notification

### 5. Build + Upload
- Nhấn ✓ (Build) để kiểm tra lỗi
- Cắm NodeMCU vào máy qua USB
- Nhấn → (Upload) để nạp code
- Mở Serial Monitor (115200 baud) để xem log

## Ngưỡng cảnh báo mặc định
| Chỉ số      | Thấp  | Cao    |
|-------------|-------|--------|
| Nhịp tim    | < 50  | > 120  |
| SpO2        | < 95% | —      |
| Nhiệt độ    | < 35°C| > 37.5°C|

## Lưu ý phần cứng
- LM35 cần **voltage divider** (3.3V → 1V) trước chân A0  
  vì ADC NodeMCU chỉ chịu tối đa **1V**
- Tất cả sensor dùng chung **I2C bus** (SDA/SCL)
- Địa chỉ I2C: MAX30102=0x57, DS1307=0x68, LCD=0x27
