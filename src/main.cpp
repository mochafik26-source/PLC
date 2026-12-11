
#include "esp32-hal-gpio.h"
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include "Interpreter.h"
const char* ssid = "Sbr";
const char* password = "sa222222";
int position = 0;

WebServer server(80);

void setup() {
    Serial.begin(115200);

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nConnected!");
    Serial.println(WiFi.localIP());

    server.on("/data", HTTP_POST, []() {

        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, server.arg("plain"));
        server.send(200, "text/plain", "OK");
        int size = doc.size();
        for(int i = 0; i < size; i++){
            String key = String(i);
            Serial.println(Interpreter(doc[key].as<JsonArray>()));

        }





    });

    server.begin();
}

void loop() {
    server.handleClient();
}
