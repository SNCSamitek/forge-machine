#include "ServoJoint.h"
#include "Arduino.h"
#include "HardwareSerial.h"
#include "constants.h"

Adafruit_PWMServoDriver ServoJoint::pwm = Adafruit_PWMServoDriver(0x40);

ServoJoint::ServoJoint(const ServoSpec& spec, int servoId, float minDeg, float maxDeg) :
servoId(servoId), spec(spec), current(0), target(0), lastMs(0), maxDeg(maxDeg), minDeg(minDeg){}

ServoJoint::ServoJoint(const ServoSpec& spec, int servoId) : servoId(servoId), spec(spec),
current(0), target(0), lastMs(0), maxDeg(spec.rangeDeg), minDeg(0){}

void ServoJoint::initDriver(){
    if(!pwm.begin()){
        Serial.println("Couldn't start servo driver");
        return;
    }
    pwm.setOscillatorFrequency(27000000);
    pwm.setPWMFreq(SERVO_FREQ);
}

void ServoJoint::begin(float startDeg){
    if(startDeg < minDeg || startDeg > maxDeg) return;
    current = target = constrain(startDeg, 0.0f, spec.rangeDeg);
    lastMs = millis();
    write(current);
}

void ServoJoint::spinContinuous(int direction){
    int value = STOP_US + SERVO_SPEED * direction;
    Serial.println(value);
    pwm.writeMicroseconds(servoId, value);
}

void ServoJoint::spinContinuous(int direction, int servo_speed){
    servo_speed = constrain(servo_speed, 0, 950);
    pwm.writeMicroseconds(servoId, STOP_US + servo_speed * direction);
}

void ServoJoint::write(float deg) {
    float us = spec.minUs + (deg / spec.rangeDeg) * (spec.maxUs - spec.minUs);
    pwm.writeMicroseconds(servoId, (uint16_t)us);
}

void ServoJoint::update(float targetDeg) {
    if(targetDeg < minDeg || targetDeg > maxDeg) return;
    this->current = constrain(targetDeg, 0.0f, spec.rangeDeg);
    Serial.println(targetDeg);
    write(current);
}

void ServoJoint::setPercentage(float zeroTo100) {
    this->update(ServoJoint::mapFloat(zeroTo100, -100.0f, 100.0f, this->minDeg, this->maxDeg));
}

float ServoJoint::mapFloat(float value, float fromLow, float fromHigh, float toLow, float toHigh) {
    float fromRange = fromHigh - fromLow;
    float toRange = toHigh - toLow;
    return (((value - fromLow) / fromRange) * toRange) + toLow;
}
