#ifndef FLEX_H
#define FLEX_H

#include <Arduino.h>

// ============================
// Pin definitions
// ============================
#define FLEX1_PIN A0
#define FLEX2_PIN A1

// ============================
// Global variables
// ============================
static int flexRaw[2];
static float flexValue[2]; // Calibrated 0–100 scale

// ============================
// Calibration constants
// ============================
// Sensor 1 (raw increases when bent)
static const int FLEX1_MIN = 835;  // straight
static const int FLEX1_MAX = 970;  // fully bent
// Sensor 2 (raw decreases when bent)
static const int FLEX2_MIN = 975;  // fully bent
static const int FLEX2_MAX = 500;  // straight

// ============================
// Initialization
// ============================
inline void initFlexSensors() {
  pinMode(FLEX1_PIN, INPUT);
  pinMode(FLEX2_PIN, INPUT);
  Serial.println("Flex sensors initialized");
}

// ============================
// Read and map both sensors
// ============================
inline void readFlexSensors() {
  flexRaw[0] = analogRead(FLEX1_PIN);
  flexRaw[1] = analogRead(FLEX2_PIN);

  // Sensor 1: 0 = straight, 100 = bent
  flexValue[0] = constrain(map(flexRaw[0], FLEX1_MIN, FLEX1_MAX, 0, 100), 0, 100);
  // Sensor 2: 0 = straight, 100 = bent (reversed mapping)
  flexValue[1] = constrain(map(flexRaw[1], FLEX2_MAX, FLEX2_MIN, 0, 100), 0, 100);
}

// ============================
// Access calibrated values
// ============================
inline float getFlexPercent(uint8_t sensorIndex) {
  if (sensorIndex > 1) return 0;
  return flexValue[sensorIndex];
}

// ============================
// Debug print
// ============================
inline void printFlexValues() {
  Serial.print("Flex raw: ");
  Serial.print(flexRaw[0]);
  Serial.print(" | ");
  Serial.print(flexRaw[1]);
  Serial.print("  Calibrated: ");
  Serial.print(flexValue[0], 1);
  Serial.print("% | ");
  Serial.print(flexValue[1], 1);
  Serial.println("%");
}

#endif
