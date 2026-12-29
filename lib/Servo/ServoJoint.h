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
    float maxDeg, minDeg;
public:
    static void initDriver();

    ServoJoint(const ServoSpec& spec, int servoId);
    ServoJoint(const ServoSpec& spec, int servoId, float minDeg, float maxDeg);
    void begin(float startDeg);
    void update(float targetDeg);
    void spinContinuous(int direction);
    void spinContinuous(int direction, int servo_speed);
};