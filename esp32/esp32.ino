#include <Arduino.h>
#include <WiFi.h>
#include "src/http_post/http_post.h"
#include "arduino_secrets.h"

String domain = "http://localhost:8080"; // do not end domain with '/'
const char *ssid = SECRET_SSID;
const char *password  = SECRET_WIFI_PASSWORD;

http_post client(domain, ESP_ID, ESP_PWD);

void init(){
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) delay(500);

    bool res = client.login();

    if (res) Serial.println("Login Success!");
    else Serial.println(" Login Failed!");
}

void setup() {
    Serial.begin(115200);
    Serial.println("Parking system starting");

    init();
}

void loop() {
    delay(100);
}
