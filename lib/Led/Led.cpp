#include "Led.h"

Led::Led(){}

void Led::init(){
    FastLED.addLeds<WS2811, data_pin, RGB>(leds, NUM_OF_LEDS);
}

void Led::setColours(int index, CRGB colour) {
    leds[index] = colour;
}

void Led::blinkColour(int index, CRGB colour){
    bool blink = 0;
    EVERY_N_MILLISECONDS(500){blink = !blink;}
    leds[index] = blink ? colour : CRGB::Black;
}

void Led::clear(){
    fill_solid(leds, NUM_OF_LEDS, CRGB::Black);
}

void Led::show(bool* sensors, bool radioOk){
    clear();
    if(sensors[NFC_R]) setColours(NFC_R, CRGB::Red);
    if(sensors[NFC_G]) setColours(NFC_G, CRGB::Green);
    if(sensors[NFC_B]) setColours(NFC_B, CRGB::Blue);
    if(sensors[MAGNET]) setColours(MAGNET, CRGB::Purple);
    if(!radioOk) blinkColour(SERIAL_CONNECTED, CRGB::Yellow);
    else setColours(SERIAL_CONNECTED, CRGB::Yellow);
    FastLED.show();
}