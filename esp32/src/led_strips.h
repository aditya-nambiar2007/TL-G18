#ifndef LED_STRIPS_H
#define LED_STRIPS_H

#include <Arduino.h>
#include "../default_values.h"

class led_strips
{
public:
    inline void init()
    {
        pinMode(LED_STRIP1_PIN, OUTPUT);
        pinMode(LED_STRIP2_PIN, OUTPUT);
        digitalWrite(LED_STRIP1_PIN, LOW);
        digitalWrite(LED_STRIP2_PIN, LOW);
    }

    inline void update(const bool occupied[])
    {
        const bool flag_3_4 = !occupied[1] || !occupied[2];
        bool flag_any = false;

        for (int i = 0; i < MAX_SLOTS; i++)
        {
            if (!occupied[i])
            {
                flag_any = true;
                break;
            }
        }

        digitalWrite(LED_STRIP1_PIN, flag_any ? HIGH : LOW);
        digitalWrite(LED_STRIP2_PIN, flag_3_4 ? HIGH : LOW);
    }
};

#endif