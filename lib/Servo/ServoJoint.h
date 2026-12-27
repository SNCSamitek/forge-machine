#pragma once
#include <Adafruit_PWMServoDriver.h>

struct ServoSpec {
    int minUs, maxUs;
    float rangeDeg;
    float maxDegPerSec;
};

class ServoJoint {
private:
    static Adafruit_PWMServoDriver pwm;
    int servoId;
    ServoSpec spec;

    float current, target;
    unsigned long lastMs;

    void write(float deg);

public:
    static void initDriver();

    ServoJoint(const ServoSpec& spec, int servoId);
    void begin(float startDeg);
    void update(float targetDeg);
    void spinContinuous(int direction);
};