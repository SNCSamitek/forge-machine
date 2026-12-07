#pragma once
#include <FastLED.h>
#include "constants.h"

class Led{
private:
    static constexpr int data_pin = LED_PIN;
    CRGB leds[NUM_OF_LEDS];

    void clear();
public:
    Led();
    void setColours(int index, CRGB colour);
    void blinkColour(int index, CRGB colour);
    void init();
    void show(bool* sensors, bool radioOk);
};
