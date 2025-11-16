#include <Arduino.h>
#include "motor.h"
#include "loadcell.h"
#include "flex.h"
#include "bluetooth.h"   // modified for continuous streaming

const float WEIGHT_THRESHOLD = 100.0;  // optional local logic
const unsigned long PUMP_RUN_MS = 2000;

unsigned long pumpStartTime = 0;
bool pumpRunning = false;

void setup() {
    Serial.begin(9600);
    Serial.println("Starting system...");

    // Initialize all modules
    initFlexSensors();
    initMotor();
//    initLoadCell(11, 12);  // DOUT, SCK
    initBluetooth();

    Serial.println("System ready.");

    Serial.println("All motors and valve off");
    allOff();

}

void loop() {
//
//    delay(5000);

    
    // -------------------- Flex sensors logic --------------------
//    readFlexSensors();
//    
//    // Example: pump logic based on weight (optional)
//    float wKg = getCurrentWeight();  // non-blocking current weight
//    if (!pumpRunning && wKg > WEIGHT_THRESHOLD) {
//        pump1On();
//        pumpStartTime = millis();
//        pumpRunning = true;
//        Serial.println("Pump triggered by weight threshold");
//    }
//    if (pumpRunning && millis() - pumpStartTime >= PUMP_RUN_MS) {
//        pump1Off();
//        pumpRunning = false;
//        Serial.println("Pump stopped after run time");
//    }

    // -------------------- Bluetooth logic --------------------
    // btLoop() handles:
    //  - Receiving start/stop/tare commands from MIT App
    //  - Sending current reading continuously when measuring = true
    
    btLoop();

//    readFlexSensors();
//    printFlexValues();

    // Small delay to prevent flooding Serial/Bluetooth
    delay(500);
}
