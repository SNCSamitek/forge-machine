#include "Telescope.h"


Telescope::Telescope(ServoJoint* servos, int numOfServos) : 
servos(servos), numOfServos(numOfServos){}

bool Telescope::init(){
    if(servos == nullptr || numOfServos != 4) return false;
    for(int i = 0; i < numOfServos; i++) servos[i].spinContinuous(STOP);
    return true;
}

Motion Telescope::radioToMove(float channel){
    if(channel > 0.9) return POS;
    if(channel < -0.9) return NEG;
    return STOP;
}
void Telescope::move(float verticalChannel, float horizontalChannel){
    goUp(radioToMove(verticalChannel));
    servos[HORT].spinContinuous((int)radioToMove(horizontalChannel));
}

void Telescope::goUp(Motion motion){
    servos[VERT_ONE].spinContinuous(motion);
    servos[VERT_TWO].spinContinuous(-motion);
    servos[VERT_THREE].spinContinuous(motion);
}

float Telescope::floatMap(float x, float in_min, float in_max, float out_min, float out_max){
  return ((x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min);
}

void Telescope::test(){
    goUp(NEG);
}

void Telescope::init_test(){
    servos[VERT_ONE].begin(0.0f);
    servos[VERT_TWO].begin(0.0f);
    servos[VERT_THREE].begin(0.0f);
}