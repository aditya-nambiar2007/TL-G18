#include "entry_gate.h"

EntryGate::EntryGate(int maxSlots) {
    _maxSlots = maxSlots;
}

void EntryGate::init() {
    ESP32PWM::allocateTimer(0);
    _servo.setPeriodHertz(50); // Standard 50Hz servo
    _servo.attach(SERVO_PIN, 500, 2400); // Pin 13, pulse width (us)
    _servo.write(0); // Ensure gate is closed initially

    pinMode(IR_PIN_ENTRY, INPUT);
    pinMode(IR_PIN_EXIT, INPUT);
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);

    digitalWrite(GREEN_LED_PIN, LOW);
    digitalWrite(RED_LED_PIN, LOW);
}

void EntryGate::processGate(int slotsOccupied, http_post &client) {
    int exitVal = digitalRead(IR_PIN_EXIT);
    int slotsAvailable = _maxSlots - slotsOccupied;
    bool isFull = slotsAvailable <= 0;

    // Handle Vehicle Exit
    if (exitVal == LOW) {
        digitalWrite(GREEN_LED_PIN, HIGH);
        _servo.write(90); // Open barrier

        // Send HTTP POST log to web backend (/api/esp32/entry-log)
        String payload = "{\"task\":\"Exit\"}";
        HTTPResponse res = client.postJSON("/api/esp32/entry-log", payload);
        if (res.success) {
            Serial.println("Exit log sent successfully (HTTP " + String(res.statusCode) + ")");
        } else {
            Serial.println("Failed to send exit log (HTTP " + String(res.statusCode) + ")");
        }

        // Wait for vehicle to pass entry sensor
        pulseIn(IR_PIN_ENTRY, LOW, 30000);
        delay(5000);
        _servo.write(0);  // Close barrier
        digitalWrite(GREEN_LED_PIN, LOW);
        return;
    }

    // Handle Vehicle Entry
    int entryVal = digitalRead(IR_PIN_ENTRY);
    if (entryVal == LOW) {
        if (isFull) {
            digitalWrite(RED_LED_PIN, HIGH);
            delay(3000);
            digitalWrite(RED_LED_PIN, LOW);
            Serial.println("Entry denied: Parking lot is full.");
        } else {
            digitalWrite(GREEN_LED_PIN, HIGH);
            _servo.write(90); // Open barrier

            // Wait for vehicle to pass exit sensor
            pulseIn(IR_PIN_EXIT, LOW, 30000);
            delay(5000);
            _servo.write(0);  // Close barrier
            digitalWrite(GREEN_LED_PIN, LOW);

            // Send HTTP POST log to web backend (/api/esp32/entry-log)
            int updatedSlotsAvailable = slotsAvailable - 1;
            if (updatedSlotsAvailable < 0) updatedSlotsAvailable = 0;
            String payload = "{\"task\":\"Entry\",\"slotsAvailable\":" + String(updatedSlotsAvailable) + "}";
            HTTPResponse res = client.postJSON("/api/esp32/entry-log", payload);
            if (res.success) {
                Serial.println("Entry log sent successfully (HTTP " + String(res.statusCode) + ")");
            } else {
                Serial.println("Failed to send entry log (HTTP " + String(res.statusCode) + ")");
            }
        }
    }
}
