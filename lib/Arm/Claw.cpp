#include "Claw.h"
#include "constants.h"

Claw::Claw(ServoJoint* servos, int num_of_servos): servos(servos), num_of_servos(num_of_servos){}

bool Claw::init(){
    if(servos == nullptr || num_of_servos != 3)
        return false;

    for(int i = 0; i < num_of_servos; i++)
        servos[i].begin(this->zero_degree_pos);
    return true;
}

void Claw::update(float shoulderChannel, float elbowChannel, float wristChanel){
    this->updateShoulder(shoulderChannel);
    this->updateElbow(elbowChannel);
    this->updateWrist(wristChanel);
}

void Claw::updateShoulder(float shoulderChannel){
    this->servos[SHOULDER].setPercentage(shoulderChannel);
}

void Claw::updateWrist(float wristChannel){
    this->servos[WRIST].setPercentage(wristChannel);
}

void Claw::updateElbow(float elbowChannel){
    Serial.println(elbowChannel);
    if(elbowChannel < 10.0f && elbowChannel > -10.0f)
        this->servos[ELBOW].update(this->zero_degree_pos);
    else if(elbowChannel < -50.0f)
        this->servos[ELBOW].update(this->zero_degree_pos - 90.0f);
    else if(elbowChannel > 50.0f)
        this->servos[ELBOW].update(this->zero_degree_pos + 90.0f);
}

void Claw::moveWrist(float angle){
    this->servos[WRIST].update(angle);
}
