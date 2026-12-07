#include "esp32-hal-gpio.h"
#include <Arduino.h>
#include <iostream>
#include <WiFi.h>
#include <string>
#include <ArduinoJson.h>
const char* ssid = "REDMI";
const char* password = "qwerty4321";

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
    WiFiClient client = server.available();

    if (client) {
        Serial.println("Client connected");

        String data = "";

        while (client.connected()) {
            while (client.available()) {
                char c = client.read();

                if (c == '\n') {
                    JsonDocument doc;

                    DeserializationError error =
                        deserializeJson(doc, data);

                    if (!error) {
                        int speed = doc["speed"];
                        bool enabled = doc["enabled"];

                        Serial.println(speed);
                        Serial.println(enabled);
                    }

                    data = "";
                }
                else {
                    data += c;
                }
            }
        }

        client.stop();
    }
}
