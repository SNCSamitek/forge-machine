#include "Telescope.h"


Telescope::Telescope(ServoJoint* servos, int numOfServos) : 
servos(servos), numOfServos(numOfServos){}

bool Telescope::init(){
    if(servos == nullptr || numOfServos != 4) return false;
    for(int i = 0; i < numOfServos; i++) servos[i].begin(VERT_MIN);
    return true;
}

void Telescope::move(float verticalChannel, float horizontalChannel){
    for(int i = 0; i < numOfServos; i++){
        if(i == HORT) {
            if(horizontalChannel < -0.9f) servos[i].update(HORT_MIN);
            else if(horizontalChannel > 0.9f) servos[i].update(HORT_MAX);
        }
        else{
            if(verticalChannel < -0.9f) servos[i].update(VERT_MIN);
            else if(verticalChannel > 0.9f) servos[i].update(300.0f);
        }
    }
}

float Telescope::floatMap(float x, float in_min, float in_max, float out_min, float out_max){
  return ((x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min);
}

void Telescope::test(){
    servos[VERT_ONE].update(300.0f);
    servos[VERT_TWO].update(300.0f);
    servos[VERT_THREE].update(300.0f);
}

void Telescope::init_test(){
    servos[VERT_ONE].begin(0.0f);
    servos[VERT_TWO].begin(0.0f);
    servos[VERT_THREE].begin(0.0f);
}