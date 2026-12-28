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
#include <LiquidCrystal_I2C.h>

//Linear Actuator for startup
void handleExtend(float extendChannel);
Motor linear_actuator = Motor(2, 3);

Motor left_up = Motor(7, 6);
Motor right_up =  Motor(9, 8);
Motor left_down = Motor(13, 12);
Motor right_down =  Motor(11, 10);

Motor motors[NUM_OF_MOTORS] = {left_up, right_up, left_down, right_down,};

Car car{motors, NUM_OF_MOTORS};

constexpr ServoSpec SF3218MG = {500, 2400, 270, 300};
constexpr ServoSpec goBilda = {500, 2500, 300, 200};

// Please initialize shoulder first, elbow second
/*
ServoJoint arm_servos[NUM_OF_SERVOS] = {ServoJoint(SF3218MG), ServoJoint(SF3218MG)};
Arm arm(arm_servos, NUM_OF_SERVOS, BICEP_LENGTH, FOREARM_LENGTH);

//Please initialize wrist first, fingers second
ServoJoint claw_servos[NUM_OF_SERVOS] = {ServoJoint(SF3218MG), ServoJoint(SF3218MG)};
Claw claw(claw_servos, NUM_OF_SERVOS);
*/
//Telescoping Arm
int lengthTelescope = 420;
ServoJoint telescope_servos[NUM_TELE_SERVOS] = {
    ServoJoint(goBilda, ID_VERT_ONE), ServoJoint(goBilda, ID_VERT_TWO), 
    ServoJoint(goBilda, ID_VERT_THREE), ServoJoint(goBilda /*temporary*/, 1)
};

Telescope telescope{telescope_servos, NUM_TELE_SERVOS};

//Radio
#if defined (ESP32)
Radio radio{&Serial, 0, 0, true};
#else
Radio radio(&Serial3);
#endif
float controllerData[NUMBER_OF_RECEIVER_CHANNELS];

//Debugging LEDs
Led leds;
Sensors sensors(MAG_PIN);

void setup() {
    Serial.begin(9600);
    Serial.println("Startup");
    radio.init();
    car.init();
    leds.init();
    if(!sensors.init()) Serial.println("PN532 not found. Check wiring or I2C switch");

    ServoJoint::initDriver();
    if(telescope.init()) Serial.println("telescope failed to initialize");
    //if(!arm.init()) Serial.println("arm failed to initialize");
    //if(!claw.init()) Serial.println("claw failed to initialize");

    for(size_t i=0; i < NUMBER_OF_RECEIVER_CHANNELS; i++) controllerData[i] = 0;
}

void loop() {
    bool radioOk = radio.update(controllerData);

    sensors.update();
    leds.show(sensors.getFlags(), radioOk);

    if(!radioOk) return;
    handleExtend(controllerData[EXTEND_CHANNEL]);
    car.moveWithControllerData(controllerData);
    telescope.move(controllerData[RADIO_TELE_VERT], controllerData[RADIO_TELE_HORT]);
    // so far i ac don't know what channels we'll be using soooo...
    // arm.move({controllerData[2], controllerData[4]});
}

void handleExtend(float extendChannel){
    int extend = round(extendChannel/100);
    if(extend == -1) linear_actuator.LA_retract();
    else if(extend == 1) linear_actuator.LA_extend();
}
