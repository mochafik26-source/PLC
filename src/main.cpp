
#include "HardwareSerial.h"
#include "esp32-hal-gpio.h"
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include "Interpreter.h"
#include "Lexer.h"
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
        JsonObject data = doc.as<JsonObject>();

        JsonArray instructions =  Lexer(data, 0);
        serializeJson(instructions, Serial);
        Serial.println();




    });

    server.begin();
}

void loop() {
    server.handleClient();
}
