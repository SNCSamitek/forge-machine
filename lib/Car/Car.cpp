#include "Car.h"
#include "Motor.h"
#include "constants.h"

Car::Car(Motor* motors, int num_motors, Motor& linear_actuator) : 
_motors(motors), _num_motors(num_motors), linear_actuator(linear_actuator){}

void Car::init(){
  for(int i = 0; i < _num_motors; i++)
    _motors[i].begin();
}

void Car::move(float vx, float vy, float omega){

  float speeds[NUM_OF_MOTORS];

  speeds[LU] = vx - vy - omega;
  speeds[RU] = vx + vy + omega;
  speeds[LD] = vx + vy - omega;
  speeds[RD] = vx - vy + omega;

  for(int i = 0; i < _num_motors; i++)
    setMotor(_motors[i], speeds[i]);
}

void Car::moveWithControllerData(const float *controllerData){
    if(round(controllerData[EXTEND_CHANNEL]/100) == -1) linear_actuator.LA_retract();
    else linear_actuator.LA_extend();

    // The speed multiplier is the little switch on the top left
    // If its on it boosts your speed
    float speedMultiplier = controllerData[BOOST_MOVEMENT_CHANNEL] >= 0.0f ? 1.0f : 0.5f;
    this->move(speedMultiplier * controllerData[X_MOVEMENT_CHANNEL], speedMultiplier * -controllerData[Y_MOVEMENT_CHANNEL], speedMultiplier * -controllerData[ROTATION_MOVEMENT_CHANNEL]);
}

void Car::setMotor(Motor& m, float speed){
  if(speed < 0)
    m.backward(-speed);
  else
    m.forward(speed);
}

void Car::test() {
    for(int i = 0; i < NUM_OF_MOTORS; i++){
      this->_motors[i].test(100.0f);
    }
}
