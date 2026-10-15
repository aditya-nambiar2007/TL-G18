#ifndef PARKING_SLOT_H
#define PARKING_SLOT_H

#include <Arduino.h>
#include "http_post.h"

class ParkingSlot {
private:
    int _slotId;
    int _detectionPin;
    bool _isOccupied;
    bool _isInitialized;

public:
    inline ParkingSlot(int slotId, int detectionPin) {
        _slotId = slotId;
        _detectionPin = detectionPin;
        _isOccupied = false;
        _isInitialized = false;
    }

    inline void init() {
        pinMode(_detectionPin, INPUT);

        // Read initial pin state
        _isOccupied = (digitalRead(_detectionPin) == LOW);
    }

    inline bool isOccupied() const {
        return _isOccupied;
    }

    inline int getSlotId() const {
        return _slotId;
    }

    inline bool update(http_post &client) {
        bool read1 = (digitalRead(_detectionPin) == LOW);
        delay(20);
        bool read2 = (digitalRead(_detectionPin) == LOW);
        if (read1 != read2) return false; // unstable / noise, ignore
        bool currentOccupied = read1;

        if (currentOccupied != _isOccupied || !_isInitialized) {
            _isOccupied = currentOccupied;
            _isInitialized = true;

            int task = _isOccupied ? 1 : 0;
            Serial.println("Slot " + String(_slotId) + ": " +
                           (_isOccupied ? "Occupied" : "Empty"));

            // String payload = "{\"parkingSlotId\":" + String(_slotId) + ",\"task\":" + String(task) + "}";
            // HTTPResponse res = client.postJSON("/api/esp32/parking-log", payload);
            // if (res.success) {
            //     Serial.println("Slot " + String(_slotId) + " state changed to " + 
            //                    (_isOccupied ? "Occupied" : "Empty") + " (HTTP " + String(res.statusCode) + ")");
            // } else {
            //     Serial.println("Failed to send HTTP log for Slot " + String(_slotId) + 
            //                    " (HTTP " + String(res.statusCode) + ")");
            // }
            return true;
        }

        return false;
    }
};

#endif
