#ifndef INTERPRETER_H
#define INTERPRETER_H
#include <Arduino.h>
#include <ArduinoJson.h>
#include "esp32-hal-gpio.h"
bool Interpreter(JsonArray instruction);

#endif
