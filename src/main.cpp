#include "esp32-hal-gpio.h"
#include <Arduino.h>
#include <iostream>
#include <WiFi.h>
#include <string>
const char* ssid = "Sbr";
const char* password = "sa222222";

WiFiServer server(5000);
WiFiClient client;

String message = "";

void setup() {
    Serial.begin(115200);

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
    }

    Serial.println(WiFi.localIP());
    
    server.begin();
}

void loop() {

    if (!client || !client.connected()) {
        client = server.available();
    }

    if (client && client.connected()) {

        while (client.available()) {
            char c = client.read();
            int pin;
            if (c == '\n') {
                message.trim();
                pin = message.toInt();
                pinMode(pin, OUTPUT);
                digitalWrite(pin, HIGH);

                message = "";
            }
            else {
                message += c;
            }
        }
    }
}