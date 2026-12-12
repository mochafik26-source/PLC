#ifndef LEXER_H
#define LEXER_H
#include <Arduino.h>
#include <ArduinoJson.h>
#include "esp32-hal-gpio.h"
JsonArray Lexer(JsonObject doc, int currectAction);

#endif
