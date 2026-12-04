#include "Led.h"
#include "constants.h"

Led::Led(int num_leds) : num_leds(num_leds) {}

int Led::init() {
    if (this->num_leds < 0 || this->num_leds > Led::MAX_NUM_LEDS) {
        return -1;
    }
    FastLED.setBrightness(255);
    FastLED.addLeds<WS2811, LED_PIN_NUMBER, RGB>(this->leds, this->num_leds);
    return 0;
}

void Led::set(int led_index, CRGB color) { this->leds[led_index] = color; }

void Led::setAll(CRGB color) {
    for (int i=0; i<this->num_leds; i++) {
        this->leds[i] = color;
    }
}

void Led::blink(CRGB color, int time) {
    this->setAll(color);
    this->show();
    delay(time);
    this->setAll(CRGB::Black);
    this->show();
    delay(time);
}

void Led::show() { FastLED.show(); }
