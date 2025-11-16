#ifndef BLUETOOTH_H
#define BLUETOOTH_H

#include <SoftwareSerial.h>
#include "loadcell.h"
#include "flex.h"
#include "motor.h"   // include motor functions

SoftwareSerial BTSerial(3,4); // RX, TX
bool measuringWeight = false;
bool sendingFlex = false;

unsigned long lastSendTime = 0;
const unsigned long sendInterval = 500; // 500 ms

inline void initBluetooth() {
    BTSerial.begin(9600);
    Serial.println("Bluetooth initialized");
}

// Send one weight reading
inline void sendCurrentReading() {
    float wKg = getCurrentWeight();
    BTSerial.println(wKg, 2);  
    Serial.print("Current Reading (kg): ");
    Serial.println(wKg, 2);
}

// Send both flex readings
inline void sendFlexReadings() {
    readFlexSensors();
    BTSerial.print(flexValue[0], 1);
    BTSerial.print(",");
    BTSerial.println(flexValue[1], 1);

    Serial.print("Flex Values: ");
    Serial.print(flexValue[0], 1);
    Serial.print(",");
    Serial.println(flexValue[1], 1);
}

// Call in main loop
inline void btLoop() {
    // Non-blocking serial read
    while (BTSerial.available() > 0) {
        
BTSerial.print("test");
        String cmd = BTSerial.readStringUntil('\n');
        cmd.trim();
        Serial.print("Command received: "); 
        Serial.println(cmd);

        // Stop any ongoing measuring before new command
        measuringWeight = false;
        sendingFlex = false;

        // Turn pumps off initially for new commands
        pump1Off();
        pump2Off();

        if (cmd == "1") {
            measuringWeight = true;
            Serial.println("Weight measurement started");
        } else if (cmd == "2") {
            sendingFlex = true;
            Serial.println("Flex measurement started");
        } else if (cmd == "3") {
            Serial.println("Extend Command");
            //extend
            pump1On();
            valveOpen();
        } else if (cmd == "4") {
            Serial.println("Grip Command");
            valveOpen();
            pump2On();
        } else if (cmd == "5") {
            Serial.println("All OFF");
            allOff();
        } else if (cmd == "STOP") {
            Serial.println("All measurements stopped");
        } else if (cmd == "TARE") {
            tareLoadCell();
            BTSerial.println("TARE_DONE");
        }
    }

    // Send readings periodically without blocking
    unsigned long now = millis();
    if (now - lastSendTime >= sendInterval) {
        lastSendTime = now;

        if (measuringWeight) sendCurrentReading();
        if (sendingFlex) sendFlexReadings();
    }
}

#endif
