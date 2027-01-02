#pragma once
#include "ServoJoint.h"
#include "constants.h"

enum Servos{VERT_ONE, VERT_TWO, VERT_THREE, HORT};
enum Motion{NEG = -1, STOP = 0, POS = 1};

struct Orientation{
    float position, max, min;
};

#define HORT_MAX 7000
#define HORT_MIN 0
//#define VERT_MAX 1000
//#define VERT_MIN 0

class Telescope{
    private:
        ServoJoint* servos;
        int numOfServos;
        int32_t lastHort, lastVert;
        int32_t horizontalPosition, verticalPosition;
        inline bool inRange(int32_t pos, int32_t MIN, int32_t MAX) {return pos >= MIN && pos <= MAX;}
    public:
        Telescope(ServoJoint*, int);
        bool init();
        void stop();
        void init_test();
        void update(float verticalChannel, float horizontalChannel);
        void moveVertical(Motion up);
        void moveHorizontal(Motion side);
        void test();
};