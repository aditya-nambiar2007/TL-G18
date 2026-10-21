# TL-G18
An IoT smart parking system uses ESP32 and IR sensors to monitor slot availability in real time. A 16x2 LCD displays available spaces, while LEDs show individual slot status. A servo motor controls the entry barrier, and a full-capacity buzzer alerts drivers, creating an automated miniature parking model.

## Servo test (without a servo library)

`servo_no_library.ino` is a standalone ESP32 test sketch that drives a servo
with GPIO pulses and no servo library. Connect the servo signal wire to GPIO 18,
power the servo from a suitable external 5 V supply, and connect the supply
ground to ESP32 GND. Do not power the servo from an ESP32 GPIO pin.

Upload the sketch, open the Serial Monitor at 115200 baud, and send `o` to open
the barrier to 90 degrees or `c` to close it to 0 degrees. Adjust the pin,
angles, and pulse-width limits in the sketch to match your wiring and servo.
