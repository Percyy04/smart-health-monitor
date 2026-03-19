#pragma once
#include <Arduino.h>
#include "sensors.h"
#include "alert.h"

void displayInit();
void updateLCD(const HealthData &data, const AlertResult &alert);
