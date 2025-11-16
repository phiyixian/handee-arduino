#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

// Pin definitions
#define PUMP1_IN1 5
#define PUMP1_IN2 6
#define PUMP2_IN3 7
#define PUMP2_IN4 8
#define VALVE_IN3 9
#define VALVE_IN4 10

inline void initMotor() {
  pinMode(PUMP1_IN1, OUTPUT);
  pinMode(PUMP1_IN2, OUTPUT);
  pinMode(PUMP2_IN3, OUTPUT);
  pinMode(PUMP2_IN4, OUTPUT);
  pinMode(VALVE_IN3, OUTPUT);
  pinMode(VALVE_IN4, OUTPUT);
  digitalWrite(PUMP1_IN1, LOW);
  digitalWrite(PUMP1_IN2, LOW);
  digitalWrite(PUMP2_IN3, LOW);
  digitalWrite(PUMP2_IN4, LOW);
  digitalWrite(VALVE_IN3, LOW);
  digitalWrite(VALVE_IN4, LOW);
  Serial.println("Motor pins initialized");
}

// Helper functions
inline void pump1On()  { digitalWrite(PUMP1_IN1, HIGH); digitalWrite(PUMP1_IN2, LOW); }
inline void pump1Off() { digitalWrite(PUMP1_IN1, LOW);  digitalWrite(PUMP1_IN2, LOW); }
inline void pump2On()  { digitalWrite(PUMP2_IN3, HIGH); digitalWrite(PUMP2_IN4, LOW); }
inline void pump2Off() { digitalWrite(PUMP2_IN3, LOW);  digitalWrite(PUMP2_IN4, LOW); }
inline void valveOpen(){ digitalWrite(VALVE_IN3, HIGH); digitalWrite(VALVE_IN4, LOW); }
inline void valveClose(){digitalWrite(VALVE_IN3, LOW);  digitalWrite(VALVE_IN4, LOW); }
inline void allOff() {
  digitalWrite(PUMP1_IN1, LOW);
  digitalWrite(PUMP1_IN2, LOW);
  digitalWrite(PUMP2_IN3, LOW);
  digitalWrite(PUMP2_IN4, LOW);
  digitalWrite(VALVE_IN3, LOW);
  digitalWrite(VALVE_IN4, LOW);
}

#endif
