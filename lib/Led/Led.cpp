#include "Led.h"

Led::Led(){}

void Led::init(){
    FastLED.addLeds<WS2811, data_pin, RGB>(leds, num_of_leds);
}

void Led::set(const bool* sensorFlags) {
    static const CRGB colours[] = {CRGB::Red, CRGB::Green, CRGB::Blue, CRGB::White, CRGB::Purple};
    static const int idx[] = {RED, GREEN, BLUE, MAGNET, SERIAL_CONNECTED};

    fill_solid(leds, num_of_leds, CRGB::Black);
    for (int i = 0; i < num_of_leds; i++) {
        if (sensorFlags[idx[i]]) leds[idx[i]] = colours[i];
    }
}

void Led::show(){
    FastLED.show();
}