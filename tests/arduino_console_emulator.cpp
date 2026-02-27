#include <Arduino.h>

#include "arduino_console_emulator.h"

void setup();
void loop();

void setup()
{
    Serial.begin(9600);
    Serial.println(F("Emulator ready."));
}

void loop()
{
    Serial.println(millis());
    delay(1000);
}