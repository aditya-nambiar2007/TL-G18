#include <Arduino.h>
#include<WiFi.h>
#include "http_post/http_post.h"
#include "arduino_secrets.h"

String domain = "http://localhost:8080"; //do not end the domain with '/'
const char *ssid = SECRET_SSID; //WiFi Name
const char *password  = SECRET_WIFI_PASSWORD; //Wifi Password

http_post client(domain);

void init(){
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) delay(500);

    // Pass only relative paths like "/data" or "api/v1/sensor"
    bool res = client.login();

    if (res) Serial.println("Login Success!");
    else Serial.println(" Login Failed!");
}

void setup() {
	Serial.begin(115200);
	Serial.println("Parking system starting");

    init();
	// TODO: Configure sensor, indicator, and actuator pins.
}

void loop() {
	// TODO: Read sensors and update indicators or the entry barrier.

	delay(100);
}
