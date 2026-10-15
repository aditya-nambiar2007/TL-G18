#ifndef ENTRY_GATE_H
#define ENTRY_GATE_H

#include <Arduino.h>
#include <ESP32Servo.h>
#include "http_post.h"
#include "../default_values.h"
#include "lcd.h"

class EntryGate
{
private:
    Servo _servo;
    int _maxSlots;

public:
    inline void init()
    {
        _maxSlots = MAX_SLOTS;
        ESP32PWM::allocateTimer(0);
        ESP32PWM::allocateTimer(1);
        ESP32PWM::allocateTimer(2);
        ESP32PWM::allocateTimer(3);
        _servo.setPeriodHertz(50);
        _servo.attach(SERVO_PIN, 600, 2400);
        _servo.write(0);

        pinMode(IR_PIN_ENTRY, INPUT_PULLUP);
        pinMode(IR_PIN_EXIT, INPUT_PULLUP);
        pinMode(GREEN_LED_PIN, OUTPUT);
        pinMode(RED_LED_PIN, OUTPUT);

        digitalWrite(GREEN_LED_PIN, LOW);
        digitalWrite(RED_LED_PIN, HIGH);
    }

    inline void processGate(int slotsOccupied, http_post &client, lcd_print &lcd)
    {
        int exitVal = digitalRead(IR_PIN_EXIT);
        int slotsAvailable = _maxSlots - slotsOccupied;
        bool isFull = slotsAvailable <= 0;

        // Handle Vehicle Exit
        if (exitVal == LOW)
        {
            Serial.println("Exit event detected.");
            digitalWrite(GREEN_LED_PIN, HIGH);
            digitalWrite(RED_LED_PIN, LOW);
            _servo.write(90);
            Serial.println("Opening gate for vehicle exit.");

            // String payload = "{\"task\":\"Exit\"}";
            // HTTPResponse res = client.postJSON("/api/esp32/entry-log", payload);
            // if (res.success)
            // {
            //     Serial.println("Exit log sent successfully (HTTP " + String(res.statusCode) + ")");
            // }
            // else
            // {
            //     Serial.println("Failed to send exit log (HTTP " + String(res.statusCode) + ")");
            // }

            pulseIn(IR_PIN_ENTRY, LOW, 30000);
            delay(5000);
            _servo.write(0);
            Serial.println("Closing gate after vehicle exit.");
            digitalWrite(GREEN_LED_PIN, LOW);
            digitalWrite(RED_LED_PIN, HIGH);
            return;
        }

        // Handle Vehicle Entry
        int entryVal = digitalRead(IR_PIN_ENTRY);
        if (entryVal == LOW)
        {
            Serial.println("Entry event detected.");
            if (isFull)
            {
                Serial.println("Entry denied: Parking lot is full.");
                lcd.clear_scr();
                lcd.write("Slots Are Full !", 0);
                digitalWrite(RED_LED_PIN, HIGH);
                tone(BUZZER_PIN, 1000);
                delay(400);
                digitalWrite(RED_LED_PIN, LOW);
                noTone(BUZZER_PIN);
                delay(400);
                digitalWrite(RED_LED_PIN, HIGH);
            }
            else
            {
                digitalWrite(GREEN_LED_PIN, HIGH);
                digitalWrite(RED_LED_PIN, LOW);
                _servo.write(90);
                Serial.println("Opening gate for vehicle entry.");

                pulseIn(IR_PIN_EXIT, LOW, 30000);
                delay(5000);
                _servo.write(0);
                Serial.println("Closing gate after vehicle entry.");
                digitalWrite(GREEN_LED_PIN, LOW);
                digitalWrite(RED_LED_PIN, HIGH);

                int updatedSlotsAvailable = slotsAvailable - 1;
                if (updatedSlotsAvailable < 0)
                    updatedSlotsAvailable = 0;
                // String payload = "{\"task\":\"Entry\",\"slotsAvailable\":" + String(updatedSlotsAvailable) + "}";
                // HTTPResponse res = client.postJSON("/api/esp32/entry-log", payload);
                // if (res.success)
                // {
                //     Serial.println("Entry log sent successfully (HTTP " + String(res.statusCode) + ")");
                // }
                // else
                // {
                //     Serial.println("Failed to send entry log (HTTP " + String(res.statusCode) + ")");
                // }
            }
        }
    }
};

#endif
