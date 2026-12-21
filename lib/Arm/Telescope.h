#pragma once
#include "ServoJoint.h"
#include "constants.h"

enum Servos{VERT_ONE, VERT_TWO, VERT_THREE, HORT};

class Telescope{
    private:
        ServoJoint* servos;
        int numOfServos;
        static float floatMap(float x, float in_min, float in_max, float out_min, float out_max);
    public:
        Telescope(ServoJoint*, int);
        bool init();
        void init_test();
        void move(float verticalChannel, float horizontalChannel);
        void test();
};