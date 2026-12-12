#include <Arduino.h>
#include <ArduinoJson.h>
#include "esp32-hal-gpio.h"
#include "Lexer.h"
JsonArray Lexer(JsonObject doc, int currentAction){
    JsonObject actions = doc["Actions"];
    JsonObject action = actions[String(currentAction)];
    JsonArray instructions = action["Instructions"];
    String transistion = action["Transistion"];

    return instructions ;

}
