#include <Arduino.h>
#include <WiFi.h>
#include "src/http_post.h"
#include "src/entry_gate.h"
#include "src/parking_slots_manager.h"
#include "arduino_secrets.h"
#include "default_values.h"

String domain = DOMAIN; // do not end domain with '/'
const char *ssid = SECRET_SSID;
const char *password  = SECRET_WIFI_PASSWORD;

http_post client(domain);
EntryGate entryGate;
parking_slots_manager P(client);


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

    //initWiFi();
    entryGate.init();
    P.init();
}

void loop() {
    P.sense();
    entryGate.processGate(P.occupiedCount(), client);
    delay(100);
}
