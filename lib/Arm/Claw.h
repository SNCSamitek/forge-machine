#pragma once
#include "ServoJoint.h"


class Claw{
    private:
        ServoJoint* servos;
        int num_of_servos;
        const float zero_degree_pos = 240.0f;
    public:
        enum ClawItem{BOTTLE, COIN, CARDBOARD, POUCHES};

        Claw(ServoJoint* s, int num_of_servos);
        bool init();
        void update(float shoulderChannel, float elbowChannel, float wristChannel);
        void updateShoulder(float shoulderChannel);
        void updateElbow(float elbowChannel);
        void updateWrist(float wristChannel);
        void moveWrist(float angle);

        void close(uint8_t item);
};
