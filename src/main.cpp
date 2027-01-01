#include "HardwareSerial.h"
#include "Servo.h"
#include "constants.h"
#include <Arduino.h>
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

// MOTOR 2: in_1 = 5, in_2 = 4
Motor linear_actuator = Motor(5, 4);

// MOTOR 3: in_1 = 7, in_2 = 6
Motor left_up = Motor(6, 7);

// MOTOR 5: in_1 = 9, in_2 = 8
Motor right_up =  Motor(9, 8);

// MOTOR 1: in_1 = 13, in_2 = 12
Motor left_down = Motor(12, 13);

// MOTOR 4: in_1 = 11, in_2 = 10
Motor right_down =  Motor(11, 10);

Motor motors[NUM_OF_MOTORS] = {left_up, right_up, left_down, right_down,};
Car car{motors, NUM_OF_MOTORS, linear_actuator};

constexpr ServoSpec SF3218MG = {500, 2400, 270, 300};
constexpr ServoSpec goBilda = {500, 2500, 300, 200};
constexpr ServoSpec TD8135MG = {500, 2500, 360, 220};

//Telescoping Arm
ServoJoint telescope_servos[NUM_TELE_SERVOS] = {
    ServoJoint(goBilda, ID_VERT_ONE), ServoJoint(goBilda, ID_VERT_TWO),
    ServoJoint(goBilda, ID_VERT_THREE), ServoJoint(goBilda, ID_HORT)
};
Telescope telescope{telescope_servos, NUM_TELE_SERVOS};

//Radio
Radio radio(&Serial3);
float controllerData[NUMBER_OF_RECEIVER_CHANNELS];

//Debugging LEDs
Led leds;
Sensors sensors(MAG_PIN);

//claws
ServoJoint clawServos[] = {{goBilda, SHOULDER_ID, 150.0f, 270.0f}, {goBilda, ELBOW_ID}, {goBilda, WRIST_ID, 160.0f, 240.0f}};
Claw claw(clawServos, 3);

Servo s;

void setup() {
    Serial.begin(9600);
    Serial.println("Startup");

    ServoJoint::initDriver();
    // if(!claw.init()) Serial.println("Claw failed to initialize");
    if(!telescope.init()) Serial.println("telescope failed to initialize");

    // radio.init();
    // car.init();
    // leds.init();
    // if(!sensors.init()) Serial.println("PN532 not found. Check wiring or I2C switch");
    // if(!arm.init()) Serial.println("arm failed to initialize");

    for(size_t i=0; i < NUMBER_OF_RECEIVER_CHANNELS; i++) controllerData[i] = 0;
}

void loop() {
    // HI Sam, I have no idea why the top motors are not spinning
    // My brain was fried yesterday but I'm sure you can figure it out
    for (int i=0; i<NUM_TELE_SERVOS; i++) {
        telescope_servos[i].spinContinuous(Motion::POS);
        delay(3000);
        telescope_servos[i].spinContinuous(Motion::NEG);
        delay(3000);
        telescope_servos[i].spinContinuous(Motion::STOP);
        delay(3000);
    }

    // bool radioOk = radio.update(controllerData);
    // sensors.update();
    // leds.show(sensors.getFlags(), radioOk);

    // if(!radioOk) return;
    // car.moveWithControllerData(controllerData);
    // telescope.update(controllerData[TELE_VERT_CHANNEL], controllerData[TELE_HORT_CHANNEL]);
    // claw.update(controllerData[SHOULDER_CHANNEL], controllerData[ELBOW_CHANNEL], controllerData[WRIST_CHANNEL]);
}
