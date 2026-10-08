#ifndef ENTRY_GATE_H
#define ENTRY_GATE_H

#include <Arduino.h>
#include <ESP32Servo.h>
#include "../http_post/http_post.h"

// Hardware Pin Definitions
#define SERVO_PIN        13
#define IR_PIN_ENTRY     37
#define IR_PIN_EXIT      38
#define GREEN_LED_PIN    10
#define RED_LED_PIN      11

// Default Gate Configuration
const int DEFAULT_MAX_SLOTS = 4;

class EntryGate {
private:
    Servo _servo;
    int _maxSlots;

public:
    EntryGate(int maxSlots = DEFAULT_MAX_SLOTS);
    void init();
    void processGate(int slotsOccupied, http_post &client);
};

#endif
