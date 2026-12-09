#include "Radio.h"
#include "HardwareSerial.h"
#include "sbus.h"
#include "constants.h"
#include <Arduino.h>

const int maxValue = 1792;
const int minValue = 172;
const int zeroValue = 992;
const float maxOut = 100.0f;
const float minOut = -100.0f;
const int deadzone = 1.0f;

#if defined (ESP32)
Radio::Radio(HardwareSerial* serial, const int8_t rxpin, const int8_t txpin,
       const bool inv) : sbus_rx(serial, rxpin, txpin, inv) {}
#else
Radio::Radio(HardwareSerial* serial) : sbus_rx(serial) {}
#endif

void Radio::init() { sbus_rx.Begin(); }

bool Radio::readControllerData() {
    if (!sbus_rx.Read())
        return false;

    data = sbus_rx.data();
    return true;
}

float Radio::normalizeControllerValue(int value) {
    float f_value = (float) value;
    float scale = (maxOut - minOut) / (float)(maxValue - minValue);
    float normalized = (f_value - zeroValue) * scale;

    if (abs(normalized) < deadzone)
        return 0.0;

    return constrain(normalized, minOut, maxOut);
}

bool Radio::update(float* controllerData) {
    if (!readControllerData())
        return false;

    for (int i = 0; i < NUMBER_OF_RECEIVER_CHANNELS; i++)
        controllerData[i] = normalizeControllerValue(data.ch[i]);

    return true;
}

void Radio::test(){
    Serial.println("Controller data");
    for (int i=0;i<NUMBER_OF_RECEIVER_CHANNELS;i++) {
        Serial.print(this->data.ch[i]);
        Serial.print(" ");
    }
    Serial.println();
}
