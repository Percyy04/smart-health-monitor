#include "sensors.h"
#include "config.h"
#include <Wire.h>
#include "MAX30105.h"
#include "heartRate.h"

static MAX30105 particleSensor;

// SparkFun heartRate filter
static byte  rates[HR_RATE_SIZE];
static byte  rateSpot    = 0;
static long  lastBeat    = 0;
static float beatsPerMinute = 0;
static int   beatAvg     = 0;

// ────────────────────────────────────────────────────────────
bool sensorsInit() {
    if (!particleSensor.begin(Wire, I2C_SPEED_FAST)) {
        Serial.println(F("[ERROR] MAX30102 not found!"));
        return false;
    }
    particleSensor.setup();
    particleSensor.setPulseAmplitudeRed(0x0A);
    particleSensor.setPulseAmplitudeGreen(0);
    Serial.println(F("[OK] MAX30102 ready"));
    return true;
}

// ────────────────────────────────────────────────────────────
//  Đọc MAX30102: Heart Rate + SpO2
// ────────────────────────────────────────────────────────────
void readMAX30102(HealthData &data) {
    long irValue  = particleSensor.getIR();
    long redValue = particleSensor.getRed();

    data.fingerDetected = (irValue > FINGER_IR_THRESHOLD);

    if (!data.fingerDetected) {
        data.heartRate = 0;
        data.spO2      = 0;
        data.valid     = false;
        return;
    }

    // Phát hiện nhịp đập
    if (checkForBeat(irValue)) {
        long delta      = millis() - lastBeat;
        lastBeat        = millis();
        beatsPerMinute  = 60.0f / (delta / 1000.0f);

        if (beatsPerMinute < 255 && beatsPerMinute > 20) {
            rates[rateSpot++] = (byte)beatsPerMinute;
            rateSpot %= HR_RATE_SIZE;

            beatAvg = 0;
            for (byte i = 0; i < HR_RATE_SIZE; i++) beatAvg += rates[i];
            beatAvg /= HR_RATE_SIZE;
        }
    }

    data.heartRate = beatAvg;
    data.spO2      = estimateSpO2(redValue, irValue);
    data.valid     = (beatAvg > 0);

    Serial.printf("[MAX30102] HR: %.0f bpm | SpO2: %.1f%%\n",
                  data.heartRate, data.spO2);
}

// ────────────────────────────────────────────────────────────
//  Đọc LM35: Nhiệt độ qua ADC A0
//  NodeMCU ADC: 0–1V → 0–1023
//  LM35: 10mV/°C  →  Temp = (raw / 1023.0) * 100
// ────────────────────────────────────────────────────────────
void readLM35(HealthData &data) {
    int   raw  = analogRead(LM35_PIN);
    float volt = (raw / 1023.0f) * 1.0f;   // max 1V vì NodeMCU ADC = 1V
    data.temperature = volt * 100.0f;

    Serial.printf("[LM35] Raw: %d | Temp: %.1f°C\n", raw, data.temperature);
}

// ────────────────────────────────────────────────────────────
//  Ước tính SpO2 theo tỉ lệ Red/IR (Beer-Lambert đơn giản)
//  SpO2 ≈ 110 − 25 × R   (R = red/ir)
// ────────────────────────────────────────────────────────────
float estimateSpO2(long red, long ir) {
    if (ir == 0) return 0;
    float ratio = (float)red / (float)ir;
    float spo2  = 110.0f - 25.0f * ratio;
    return constrain(spo2, 80.0f, 100.0f);
}
