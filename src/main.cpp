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

Motor linear_actuator = Motor(2, 3);
Motor left_up = Motor(7, 6);
Motor right_up =  Motor(9, 8);
Motor left_down = Motor(13, 12);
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
ServoJoint clawServos[] = {{goBilda, SHOULDER_ID, 60.0f, 202.0f}, {goBilda, ELBOW_ID}, {goBilda, WRIST_ID}};
Claw claw(clawServos, 3);

void setup() {
    Serial.begin(9600);
    Serial.println("Startup");

    ServoJoint::initDriver();
    if(!claw.init()) Serial.println("Claw failed to initialize");
    //if(telescope.init()) Serial.println("telescope failed to initialize");

    radio.init();
    // car.init();
    // leds.init();
    // if(!sensors.init()) Serial.println("PN532 not found. Check wiring or I2C switch");
    // if(!arm.init()) Serial.println("arm failed to initialize");

    for(size_t i=0; i < NUMBER_OF_RECEIVER_CHANNELS; i++) controllerData[i] = 0;
}

void loop() {

    bool radioOk = radio.update(controllerData);
    // radio.test();
    // Serial.println(controllerData[SHOULDER_CHANNEL]);
    // delay(1000);
    // return;

    // sensors.update();
    // leds.show(sensors.getFlags(), radioOk);

    if(!radioOk) return;

    // car.moveWithControllerData(controllerData);
    // telescope.move(controllerData[RADIO_TELE_VERT], controllerData[RADIO_TELE_HORT]);
    claw.update(controllerData[SHOULDER_CHANNEL], controllerData[ELBOW_CHANNEL], controllerData[WRIST_CHANNEL]);
}
