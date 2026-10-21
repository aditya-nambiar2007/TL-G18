#include <Arduino.h>
#include <WiFi.h>
#include "src/http_post.h"
#include "src/entry_gate.h"
#include "src/parking_slots_manager.h"
#include "src/lcd.h"
#include "src/led_strips.h"
#include "arduino_secrets.h"
#include "default_values.h"

String domain = DOMAIN; // do not end domain with '/'
const char *ssid = SECRET_SSID;
const char *password  = SECRET_WIFI_PASSWORD;

http_post client(domain);
EntryGate entryGate;
parking_slots_manager P(client);
lcd_print lcd;
led_strips strips;


void initWiFi(){
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) delay(500);

    bool res = client.login();

    if (res) Serial.println("Login Success!");
    else Serial.println("Login Failed!");
}

void setup() {
    Serial.begin(115200);
    Serial.println("Parking system starting");
    lcd.init();
    //initWiFi();
    entryGate.init();
    P.init();
    strips.init();
    lcd.clear_scr();
    lcd.print_status(P.occupied());
    strips.update(P.occupied());
}

void loop() {
    P.sense();
    if (P.hasChanged()) {
        lcd.print_status(P.occupied());
        strips.update(P.occupied());
    }
    entryGate.processGate(P.occupiedCount(), client, lcd);

    // Only flush HTTP posts when WiFi is actually up.
    // This keeps the sensor-polling path crash-free when WiFi is disabled.
    if (WiFi.status() == WL_CONNECTED) {
        P.postUpdates();
    }

    delay(100);
}
