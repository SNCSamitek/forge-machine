#pragma once
#include <FastLED.h>

enum FlagTypes{
    RED, GREEN, BLUE,
    MAGNET,
    SERIAL_CONNECTED
};

class Led{
private:
    static constexpr int data_pin = 6;
    static constexpr int num_of_leds = 5;
    CRGB leds[num_of_leds];
public:
    Led();
    void init();
    void set(const bool*);
    void show();
};