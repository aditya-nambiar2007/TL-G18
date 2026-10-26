#ifndef PARKING_SLOTS_MANAGER_H
#define PARKING_SLOTS_MANAGER_H

#include"http_post.h"
#include <Arduino.h>
#include "parking_slot.h"
#include "default_values.h"

class parking_slots_manager
{
private:
    http_post *client;
    ParkingSlot P1;
    ParkingSlot P2;
    ParkingSlot P3;
    ParkingSlot P4;
    bool _occupied[MAX_SLOTS];
    
public:
    parking_slots_manager(http_post &client1)
        : client(&client1),
          P1(1, PARKING_SLOT1_IR),
          P2(2, PARKING_SLOT2_IR),
          P3(3, PARKING_SLOT3_IR),
          P4(4, PARKING_SLOT4_IR) {
    }

    inline void updateClient(http_post &client1) {
        client = &client1;
    }

    inline void init() {
        P1.init();
        P2.init();
        P3.init();
        P4.init();
    }

    bool _changed = false;

    inline void sense() {
        _changed = false;
        // Pure GPIO reads – safe to call every loop() tick with no WiFi.
        _changed |= P1.update();
        _changed |= P2.update();
        _changed |= P3.update();
        _changed |= P4.update();
    }

    // Call this only when WiFi is connected to flush any pending HTTP posts.
    inline void postUpdates() {
        P1.postUpdate(*client);
        P2.postUpdate(*client);
        P3.postUpdate(*client);
        P4.postUpdate(*client);
    }

    inline bool hasChanged() {
        return _changed;
    }

    inline bool *occupied() {
        _occupied[0] = P1.isOccupied();
        _occupied[1] = P2.isOccupied();
        _occupied[2] = P3.isOccupied();
        _occupied[3] = P4.isOccupied();
        return _occupied;
    }

    inline int occupiedCount() {
        int count = 0;
        if (P1.isOccupied()) count++;
        if (P2.isOccupied()) count++;
        if (P3.isOccupied()) count++;
        if (P4.isOccupied()) count++;
        return count;
    }

    inline bool isFull() {
        return occupiedCount() >= MAX_SLOTS;
    }
};

#endif
