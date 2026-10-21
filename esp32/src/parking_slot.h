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
    bool _pendingPost;  // true when a state change needs to be sent via HTTP

public:
    inline ParkingSlot(int slotId, int detectionPin) {
        _slotId = slotId;
        _detectionPin = detectionPin;
        _isOccupied = false;
        _isInitialized = false;
        _pendingPost = false;
    }

    inline void init() {
        pinMode(_detectionPin, INPUT);
        // Read initial pin state
        _isOccupied = (digitalRead(_detectionPin) == LOW);
        _isInitialized = true;
    }

    inline bool isOccupied() const {
        return _isOccupied;
    }

    inline int getSlotId() const {
        return _slotId;
    }

    // --- FIX: pure GPIO sensor read, NO http_post dependency ---
    // Reads the IR sensor with a debounce check and updates internal state.
    // Returns true if the occupancy state changed.
    // Does NOT touch the network stack, so it is safe to call every loop() tick
    // even when WiFi is disabled or not connected.
    inline bool update() {
        bool read1 = (digitalRead(_detectionPin) == LOW);
        delay(20);
        bool read2 = (digitalRead(_detectionPin) == LOW);
        if (read1 != read2) return false; // unstable / noise, ignore

        bool currentOccupied = read1;
        if (currentOccupied != _isOccupied) {
            _isOccupied = currentOccupied;
            _pendingPost = true; // flag for HTTP send when WiFi is available

            Serial.println("Slot " + String(_slotId) + ": " +
                           (_isOccupied ? "Occupied" : "Empty"));
            return true;
        }
        return false;
    }

    // --- Sends the pending state-change to the server (call only when WiFi up) ---
    // Returns true if the post succeeded (or there was nothing pending).
    inline bool postUpdate(http_post &client) {
        if (!_pendingPost) return true;

        int task = _isOccupied ? 1 : 0;
        String payload = "{\"parkingSlotId\":" + String(_slotId) +
                         ",\"task\":" + String(task) + "}";
        HTTPResponse res = client.postJSON("/api/esp32/parking-log", payload);
        if (res.success) {
            Serial.println("Slot " + String(_slotId) + " HTTP " + String(res.statusCode));
            _pendingPost = false;
            return true;
        } else {
            Serial.println("Slot " + String(_slotId) + " HTTP failed (" +
                           String(res.statusCode) + ") - will retry.");
            return false;
        }
    }
};

#endif
