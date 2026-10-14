#ifndef LCD_PRINT_H
#define LCD_PRINT_H

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "../default_values.h"

class lcd_print
{
private:
    LiquidCrystal_I2C lcd;
    bool occupied[MAX_SLOTS];

public:
    inline lcd_print() : lcd(0x27, 16, 2)
    {
    }
    inline void init(){
        Wire.begin(21, 22);
        lcd.init();
        lcd.backlight();
        lcd.clear();
        for (int i = 0; i < MAX_SLOTS; i++)
        {
            occupied[i] = false;
        }
    
        lcd.setCursor(0, 0);
        lcd.print("Welcome!");
        lcd.setCursor(0, 1);
        lcd.print("Have a nice day;");

    }
    inline void write(String s, int line)
    {
        lcd.setCursor(0, line);
        lcd.print(s);
    }

    inline void setStatus(const bool newStatus[])
    {
        for (int i = 0; i < MAX_SLOTS; i++)
        {
            occupied[i] = newStatus[i];
        }
    }

    inline void print_status()
    {
        int freeCount = 0;
        for (int i = 0; i < MAX_SLOTS; i++)
        {
            if (!occupied[i])
                freeCount++;
        }

        lcd.setCursor(0, 0);
        String line0 = "Avail: " + String(freeCount) + "/" + String(MAX_SLOTS) + " slots";
        while (line0.length() < 16)
            line0 += " ";
        lcd.print(line0);

        lcd.setCursor(0, 1);
        String line1 = "";
        for (int i = 0; i < MAX_SLOTS; i++)
        {
            int slotNum = i + 1;
            line1 += "S" + String(slotNum) + ":" + (occupied[i] ? "F " : "A ");
        }
        while (line1.length() < 16)
            line1 += " ";
        lcd.print(line1);
    }

    inline void print_status(const bool newStatus[])
    {
        setStatus(newStatus);
        print_status();
    }

    inline void clear_scr()
    {
        lcd.clear();
    }
};

#endif
