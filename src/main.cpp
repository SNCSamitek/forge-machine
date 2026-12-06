#include "HardwareSerial.h"
#include "constants.h"
#include <Arduino.h>
#include <Arm.h>
#include <Claw.h>
#include <Telescope.h>
#include <Car.h>
#include <Motor.h>
#include <Radio.h>
#include <ServoJoint.h>
#include <Led.h>
#include <Sensors.h>

/*
Motor left_up = Motor(6, 7);
Motor right_up = Motor(9, 8);
Motor left_down = Motor(10, 11);
Motor right_down = Motor(13, 12);

Motor motors[NUM_OF_MOTORS] = {left_up, right_up, left_down, right_down,};

Car car{motors, NUM_OF_MOTORS};

constexpr ServoSpec SF3218MG = {500, 2400, 270, 300};

// Please initialize shoulder first, elbow second
ServoJoint arm_servos[NUM_OF_SERVOS] = {ServoJoint(SF3218MG), ServoJoint(SF3218MG)};
Arm arm(arm_servos, NUM_OF_SERVOS, BICEP_LENGTH, FOREARM_LENGTH);

//Please initialize wrist first, fingers second
ServoJoint claw_servos[NUM_OF_SERVOS] = {ServoJoint(SF3218MG), ServoJoint(SF3218MG)};
Claw claw(claw_servos, NUM_OF_SERVOS);

//Telescoping Arm
int lengthTelescope = 420;
Telescope telescope{ServoJoint(SF3218MG), lengthTelescope};

//Radio
#if defined (ESP32) 
Radio radio{&Serial, 0, 0, true};
#else 
Radio radio(&Serial3);
#endif
float controllerData[16];
*/

//Debugging LEDs
const int MAG_PIN = A0;
Led leds;
Sensors sensors(MAG_PIN);
void setup() {
    /*
    Serial.begin(9600);
    Serial.println("Startup");
    radio.init();
    car.init();
    ServoJoint::initDriver();
    if(!arm.init()) Serial.println("arm failed to initialize");
    if(!claw.init()) Serial.println("claw failed to initialize");

    for(size_t i=0;i<16;i++) controllerData[i] = 0;
    */
    Serial.begin(9600);
    Serial.println("Startup");
    sensors.init();
    leds.init();
}

void loop() {
    /*
    bool radioOk = radio.update(controllerData);
    //if(!radioOk) return; 
    //car.move(controllerData[1], controllerData[0], controllerData[3]);
    // so far i ac don't know what channels we'll be using soooo...
    // arm.move({controllerData[2], controllerData[4]});*/

    sensors.update();
    leds.show(sensors.getFlags(), true);
}
