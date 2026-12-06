#pragma once
#include <Adafruit_PN532.h>
#include "constants.h"

class Sensors{
    private:
        Adafruit_PN532 nfc{255, 255};
        int magnet_pin;
        bool sensorFlags[NUM_SENSOR_FLAGS];
        
        void initNfc();
        void updateNfc();

        inline void initMag(){pinMode(magnet_pin, INPUT);}
        inline void updateMag(){
            int mag_val = analogRead(magnet_pin);
            sensorFlags[MAGNET] = (mag_val < 100 || mag_val > 140);
        }
    public:
        Sensors(int magnet_pin);
        void init();
        void update();
        bool* getFlags(){return sensorFlags;}
};