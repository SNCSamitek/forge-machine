#pragma once
#include <FastLED.h>

enum FlagTypes{
    RED, GREEN, BLUE,
    MAGNET,
    SERIAL_CONNECTED
};

class Led{
private:
    static constexpr int MAX_NUM_LEDS = 10;
    int num_leds;
    CRGB leds[MAX_NUM_LEDS];
public:
    Led(int num_leds);
    int init();
    void set(int led_index, CRGB color);
    void setAll(CRGB color);
    void show();
    void blink(CRGB color, int time);
};
