#ifndef PARKING_SLOT_H
#define PARKING_SLOT_H

#include <Arduino.h>
#include "http_post.h"

class ParkingSlot {
private:
    int _slotId;
    int _detectionPin;
    int _redLedPin;
    int _greenLedPin;
    bool _isOccupied;
    bool _isInitialized;

public:
    inline ParkingSlot(int slotId, int detectionPin, int redLedPin, int greenLedPin) {
        _slotId = slotId;
        _detectionPin = detectionPin;
        _redLedPin = redLedPin;
        _greenLedPin = greenLedPin;
        _isOccupied = false;
        _isInitialized = false;
    }

    inline void init() {
        pinMode(_detectionPin, INPUT);
        pinMode(_redLedPin, OUTPUT);
        pinMode(_greenLedPin, OUTPUT);

        // Read initial pin state
        _isOccupied = (digitalRead(_detectionPin) == LOW);
        updateLEDs();
    }

    inline void updateLEDs() {
        if (_isOccupied) {
            digitalWrite(_redLedPin, HIGH);   // Red ON when occupied
            digitalWrite(_greenLedPin, LOW);   // Green OFF
        } else {
            digitalWrite(_redLedPin, LOW);    // Red OFF
            digitalWrite(_greenLedPin, HIGH);  // Green ON when empty
        }
    }

    inline bool isOccupied() const {
        return _isOccupied;
    }

    inline int getSlotId() const {
        return _slotId;
    }

    inline bool update(http_post &client) {
        bool currentOccupied = (digitalRead(_detectionPin) == LOW);

        if (currentOccupied != _isOccupied || !_isInitialized) {
            _isOccupied = currentOccupied;
            _isInitialized = true;
            updateLEDs();

            int task = _isOccupied ? 1 : 0; // 1 = Entry/Occupied, 0 = Exit/Empty
            String payload = "{\"parkingSlotId\":" + String(_slotId) + ",\"task\":" + String(task) + "}";

            HTTPResponse res = client.postJSON("/api/esp32/parking-log", payload);
            if (res.success) {
                Serial.println("Slot " + String(_slotId) + " state changed to " + 
                               (_isOccupied ? "Occupied" : "Empty") + " (HTTP " + String(res.statusCode) + ")");
            } else {
                Serial.println("Failed to send HTTP log for Slot " + String(_slotId) + 
                               " (HTTP " + String(res.statusCode) + ")");
            }
            return true; 
        }

        return false; 
    }
};

#endif
