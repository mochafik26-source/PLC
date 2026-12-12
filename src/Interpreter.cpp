#include <Arduino.h>
#include "Interpreter.h"
#include "esp32-hal-gpio.h"
#include <ArduinoJson.h>

bool Interpreter(JsonArray instruction) {

    String type = instruction[0].as<String>();
    String mode = instruction[1].as<String>();
    int pin = instruction[2].as<int>();
    String state = instruction[3].as<String>();
    if (type == "INPUT" && mode == "DIGITAL"){
        pinMode(pin, INPUT);
        bool pass = false;

        while(pass == false){
            int value = digitalRead(pin);
            if(value == HIGH && state == "HIGH"){
                pass = true;
            }
            else if(value == LOW && state == "LOW"){
                pass = true;
            }
        }
        pass = false;
        return true;
    }
    else if(type == "OUTPUT" && mode == "DIGITAL"){
        pinMode(pin, OUTPUT);
        if(state == "HIGH"){
            digitalWrite(pin, HIGH);

        }
        else if(state == "LOW"){
            digitalWrite(pin, LOW);
        }
        return true;
    }
    return false;
}
