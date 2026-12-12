#pragma once
#include <Adafruit_PN532.h>
#include "constants.h"

class Sensors{
    private:
        Adafruit_PN532 nfc{255, 255};
        bool nfcReady;
        int magnet_pin;
        bool sensorFlags[NUM_SENSOR_FLAGS] = {};
        
        bool initNfc();
        void updateNfc();

        inline void initMag(){pinMode(magnet_pin, INPUT);}
        int updateMag();
    public:
        Sensors(int magnet_pin);
        bool init();
        int update();
        bool* getFlags(){return sensorFlags;}
};