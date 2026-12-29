#pragma once
#include <Adafruit_PN532.h>
#include "constants.h"

class Sensors{
    private:
        Adafruit_PN532 nfc{255, 255};
        bool nfcReady;
        int magnet_pin;
        bool sensorFlags[NUM_SENSOR_FLAGS] = {};


        inline void initMag(){pinMode(magnet_pin, INPUT);}
        int updateMag();
        bool containsSubsequence(const uint8_t* data, size_t dataLen, const uint8_t* wanted, size_t wantedLen);
    public:
        Sensors(int magnet_pin);
        bool initNfc();
        void updateNfc();
        bool init();
        int update();
        bool* getFlags(){return sensorFlags;}
};
