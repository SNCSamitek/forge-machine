#include "Telescope.h"


Telescope::Telescope(ServoJoint* servos, int numOfServos) : 
servos(servos), numOfServos(numOfServos){}

bool Telescope::init(){
    if(servos == nullptr || numOfServos != 4)
        return false;

    for(int i = 0; i < numOfServos; i++)
        servos[i].begin(135.0f);
    return true;
}

void Telescope::move(float verticalChannel, float horizontalChannel){
    float raise = floatMap(verticalChannel, -1.0f, 1.0f, 0.0f, 270.0f);
    float extend = floatMap(horizontalChannel, -1.0f, 1.0f, 0.0f, 270.0f);

    for(int i = 0; i < numOfServos; i++){
        if(i == HORT) servos[i].update(extend);
        else servos[i].update(raise);
    }
}

float Telescope::floatMap(float x, float in_min, float in_max, float out_min, float out_max){
  return ((x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min);
}