#include "Telescope.h"


Telescope::Telescope(ServoJoint* servos, int numOfServos) :
servos(servos), numOfServos(numOfServos), verticalPosition(0), horizontalPosition(0),
lastHort(0), lastVert(0){}

bool Telescope::init(){
    if(servos == nullptr || numOfServos != 4) return false;
    for(int i = 0; i < numOfServos; i++) servos[i].spinContinuous(STOP);
    lastHort = millis();
    lastVert = millis();
    return true;
}

void Telescope::update(float verticalChannel, float horizontalChannel){
    moveVertical((Motion)round(verticalChannel/100));
    moveHorizontal((Motion)round(horizontalChannel/100));
}


void Telescope::moveVertical(Motion motion){
    /*verticalPosition = constrain(verticalPosition, VERT_MIN, VERT_MAX);

    int32_t dt = millis() - lastVert;
    verticalPosition += motion*dt;
    lastVert = millis();

    if(!inRange(verticalPosition, VERT_MIN, VERT_MAX)) {
        servos[VERT_ONE].spinContinuous(STOP);
        servos[VERT_TWO].spinContinuous(STOP);
        servos[VERT_THREE].spinContinuous(STOP);
    }else{
        servos[VERT_ONE].spinContinuous(-motion);
        servos[VERT_TWO].spinContinuous(motion);
        servos[VERT_THREE].spinContinuous(-motion);
    }*/
    servos[VERT_ONE].spinContinuous(-motion);
    servos[VERT_TWO].spinContinuous(motion, 225);
    servos[VERT_THREE].spinContinuous(-motion);
}

//td3128 stopus 1450, maxus 2500, minus 500
void Telescope::moveHorizontal(Motion motion){
    /*
    horizontalPosition = constrain(horizontalPosition, HORT_MIN, HORT_MAX);

    int32_t dt = millis() - lastHort;
    horizontalPosition += motion*dt;
    lastHort = millis();

    if(!inRange(horizontalPosition, HORT_MIN, HORT_MAX)) servos[HORT].spinContinuous(STOP);
    else servos[HORT].spinContinuous(-motion, 250);*/
    servos[HORT].spinContinuous(-motion, 250);
}

void Telescope::stop(){
    lastVert = millis();
    lastHort = millis();
    for(int i = 0; i < numOfServos; i++) servos[i].spinContinuous(STOP);
}
void Telescope::test(){
    servos[HORT].spinContinuous(POS, 950);
}

void Telescope::init_test(){
}
