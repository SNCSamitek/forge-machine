#include "Claw.h"
#include "constants.h"

Claw::Claw(ServoJoint* servos, int num_of_servos): servos(servos), num_of_servos(num_of_servos){}

bool Claw::init(){
    if(servos == nullptr || num_of_servos != 3)
        return false;

    for(int i = 0; i < num_of_servos; i++)
        servos[i].begin(150.0f);
    return true;
}

void Claw::update(float shoulderChannel, float elbowChannel, float wristChanel){
    this->updateShoulder(shoulderChannel);
    this->updateElbow(elbowChannel);
}

void Claw::updateShoulder(float shoulderChannel){
    this->servos[SHOULDER].setPercentage(shoulderChannel);
}

void Claw::updateElbow(float elbowChannel){
    Serial.println(elbowChannel);
    if(elbowChannel < 10.0f && elbowChannel > -10.0f)
        this->servos[ELBOW].update(150.0f);
    else if(elbowChannel < -50.0f)
        this->servos[ELBOW].update(60.0f);
    else if(elbowChannel > 50.0f)
        this->servos[ELBOW].update(210.0f);
}

void Claw::moveWrist(float angle){
    this->servos[WRIST].update(angle);
}

void Claw::close(uint8_t item){
    switch(item){
        case BOTTLE:
            this->servos[FINGER].update(420.0f); //write better angle later lmao
            break;
        case COIN:
            this->servos[FINGER].update(420.0f); //write better angle later lmao
            break;
        case CARDBOARD:
            this->servos[FINGER].update(420.0f); //write better angle later lmao
            break;
        case POUCHES:
            this->servos[FINGER].update(420.0f); //write better angle later lmao
            break;
        default:
            break;
    }
}
