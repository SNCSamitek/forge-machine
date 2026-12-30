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
#include <Servo.h>

//Linear Actuator for startup
void handleExtend(float extendChannel);
Motor linear_actuator = Motor(2, 3);

Motor left_up = Motor(7, 6);
Motor right_up =  Motor(9, 8);
Motor left_down = Motor(13, 12);
Motor right_down =  Motor(11, 10);

Motor motors[NUM_OF_MOTORS] = {left_up, right_up, left_down, right_down,};

Car car{motors, NUM_OF_MOTORS};

enum Mode{POSITIONAL, CONTINUOUS};
void sendCommand(const byte* cmd, size_t len, unsigned long waitMs);
void changeGoBildaMode(Mode mode);

constexpr ServoSpec SF3218MG = {500, 2400, 270, 300};
constexpr ServoSpec goBilda = {500, 2500, 300, 200};
constexpr ServoSpec TD8135MG = {500, 2500, 360, 220};

// Please initialize shoulder first, elbow second
/*
ServoJoint arm_servos[NUM_OF_SERVOS] = {ServoJoint(SF3218MG), ServoJoint(SF3218MG)};
Arm arm(arm_servos, NUM_OF_SERVOS, BICEP_LENGTH, FOREARM_LENGTH);

//Please initialize wrist first, fingers second
ServoJoint claw_servos[NUM_OF_SERVOS] = {ServoJoint(SF3218MG), ServoJoint(SF3218MG)};
Claw claw(claw_servos, NUM_OF_SERVOS);
*/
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
    claw.init();

    // if(claw.init()) Serial.println("Claw failed to initialize");
    // if(telescope.init()) Serial.println("telescope failed to initialize");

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

    // handleExtend(controllerData[EXTEND_CHANNEL]);
    // car.moveWithControllerData(controllerData);
    // telescope.move(controllerData[RADIO_TELE_VERT], controllerData[RADIO_TELE_HORT]);
    claw.update(controllerData[SHOULDER_CHANNEL], controllerData[ELBOW_CHANNEL], controllerData[WRIST_CHANNEL]);
    // delay(1000);
    // so far i ac don't know what channels we'll be using soooo...
    // arm.move({controllerData[2], controllerData[4]});
}

void handleExtend(float extendChannel){
    int extend = round(extendChannel/100);
    if(extend == -1) linear_actuator.LA_retract();
    else if(extend == 1) linear_actuator.LA_extend();
}

const byte CMD_1[]  = {255, 255, 254, 2, 1, 254};
const byte CMD_2[]  = {255, 255, 1, 4, 2, 21, 1, 226};
const byte CMD_3[]  = {255, 255, 1, 4, 3, 52, 0, 195};
const byte CMD_4C[] = {
  255, 255, 1, 47, 3, 6, 50, 20, 0, 5,
  0, 10, 0, 10, 0, 30, 0, 0, 0, 3,
  255, 1, 0, 0, 0, 65, 3, 197, 1, 244,
  1, 255, 0, 0, 2, 6, 14, 5, 170, 3,
  232, 0, 20, 0, 0, 0, 0, 3, 232, 0,
  153
};

const byte CMD_4S[] = {
  255, 255, 1, 47, 3, 6, 2, 30, 0, 5,
  0, 15, 0, 45, 0, 0, 0, 0, 15, 3,
  252, 0, 0, 0, 0, 65, 3, 197, 0, 0,
  1, 255, 1, 0, 2, 9, 196, 1, 244, 3,
  232, 0, 1, 0, 0, 0, 0, 3, 232, 0,
  178
};
const byte CMD_5[]  = {255, 255, 1, 4, 3, 52, 1, 194};


struct Command {const byte *data; size_t len; unsigned long waitMs;};

const Command POSITIONAL_MODE[] = {
    {CMD_4S, sizeof(CMD_4S), 6},
    {CMD_5,  sizeof(CMD_5),  2},
};

const Command CONTINUOUS_MODE[] = {
    {CMD_1,  sizeof(CMD_1),  2},
    {CMD_2,  sizeof(CMD_2),  2},
    {CMD_3,  sizeof(CMD_3),  3},
    {CMD_4C, sizeof(CMD_4C), 6},
    {CMD_5,  sizeof(CMD_5),  2},
};

void sendCommand(const byte* cmd, size_t len, unsigned long waitMs){
  Serial2.begin(76800);
  Serial2.write(cmd, len);
  Serial2.flush();
  Serial2.end();
  pinMode(SERVO_PROGRAM_PIN, INPUT_PULLUP);
  delay(waitMs);
}

void changeGoBildaMode(Mode mode){
    if(mode == POSITIONAL) {
        for(const Command& c : POSITIONAL_MODE) {
            sendCommand(c.data, c.len, c.waitMs);
        }
        return;
    }

    for(const Command& c : CONTINUOUS_MODE) {
        sendCommand(c.data, c.len, c.waitMs);
    }
}
