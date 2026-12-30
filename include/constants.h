#pragma once

//Extender
#define EXTEND_CHANNEL 5

//Car
#define NUM_OF_MOTORS 4
enum MotorIndex { LU, RU, LD, RD };

enum MovesIndex { VX, VY, ROT };
#define NUMBER_OF_RECEIVER_CHANNELS 16
#define X_MOVEMENT_CHANNEL 1
#define Y_MOVEMENT_CHANNEL 0
#define ROTATION_MOVEMENT_CHANNEL 3
#define BOOST_MOVEMENT_CHANNEL 4

//Arm
const float FOREARM_LENGTH = 10.0f;
const float BICEP_LENGTH = 10.0f;
enum { shoulderAngle, elbowAngle };

const int SERVO_FREQ = 50;
#define NUM_OF_SERVOS 2

//Servo
#define SERVO_PROGRAM_PIN 16

//Telescope
#define NUM_TELE_SERVOS 4

#define TELE_VERT_CHANNEL 8
#define TELE_HORT_CHANNEL 9

#define STOP_US 1450
#define SERVO_SPEED 250

#define ID_VERT_ONE 4
#define ID_VERT_TWO 5
#define ID_VERT_THREE 3
#define ID_HORT 8

//Sensors
#define NUM_SENSOR_FLAGS 4
#define MAG_PIN A0
#define MAG_LOW 130
#define MAG_HIGH 170
enum FlagTypes{NFC_R, NFC_G, NFC_B, MAGNET};

//Claw
#define SHOULDER_CHANNEL 2
#define ELBOW_CHANNEL 11
#define WRIST_CHANNEL 12

#define SHOULDER_ID 6
#define ELBOW_ID 9
#define WRIST_ID 15

enum ClawJoints{SHOULDER, ELBOW, WRIST};


//Leds
#define NUM_OF_LEDS 5
#define LED_PIN 52
