#ifndef LOADCELL_H
#define LOADCELL_H

#include <Arduino.h>
#include "HX711.h"

static HX711 scale;

// ✅ Pre-set calibration for grip-strength range (0–70 kg)
static float calibration_factor = 180000.0;  // try 180k first

inline void initLoadCell(uint8_t dout, uint8_t sck) {
    scale.begin(dout, sck);
    scale.set_scale(calibration_factor); // convert directly to kg
    scale.tare();
    Serial.println("Load cell initialized and tared");
}

// ✅ Return current grip force in kilograms
inline float getCurrentWeight() {
    if (!scale.is_ready()) return 0.0;
    float wKg = scale.get_units(10);     // directly gives kg
    if (wKg < 0) wKg = 0;                // prevent negatives
    return wKg;
}

inline void tareLoadCell() {
    if (scale.is_ready()) {
        scale.tare();
        Serial.println("Scale tared");
    }
}

#endif
