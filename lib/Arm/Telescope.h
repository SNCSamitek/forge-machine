#pragma once
#include "ServoJoint.h"
#include "constants.h"

enum Servos{VERT_ONE, VERT_TWO, VERT_THREE, HORT};
enum Motion{NEG = -1, STOP = 0, POS = 1};

struct Orientation{
    float position, max, min;
};

#define HORT_MAX 420.0f
#define HORT_MIN 420.0f
#define VERT_MAX 420.0f
#define VERT_MIN 420.0f

class Telescope{
    private:
        ServoJoint* servos;
        int numOfServos;
        uint32_t lastHort, lastVert;
        uint32_t horizontalPosition, verticalPosition;
        inline bool inRange(uint32_t pos, uint32_t MIN, uint32_t MAX) {return pos >= MIN && pos <= MAX;}
    public:
        Telescope(ServoJoint*, int);
        bool init();
        void init_test();
        void update(float verticalChannel, float horizontalChannel);
        void moveVertical(Motion up);
        void moveHorizontal(Motion side);
        void test();
};