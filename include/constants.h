#pragma once

//Car
#define NUM_OF_MOTORS 4
enum MotorIndex { LU, RU, LD, RD };

enum MovesIndex { VX, VY, ROT };
#define NUMBER_OF_RECEIVER_CHANNELS 16

//Arm
const float FOREARM_LENGTH = 10.0f;
const float BICEP_LENGTH = 10.0f;
enum { shoulderAngle, elbowAngle };

const int SERVO_FREQ = 50;
#define NUM_OF_SERVOS 2

//Telescope
#define NUM_TELE_SERVOS 4

#define RADIO_TELE_VERT 5
#define RADIO_TELE_HORT 6

#define HORT_MIN 0.0f //to be calibrated
#define HORT_MAX 300.0f //to be calibrated
#define VERT_MIN 0.0f //calibrated
#define VERT_MAX 300.0f //to be calibrated

#define ID_VERT_ONE 0
#define ID_VERT_TWO 5
#define ID_VERT_THREE 15

//Sensors
#define NUM_SENSOR_FLAGS 4
#define MAG_PIN A0
#define MAG_LOW 130
#define MAG_HIGH 170
enum FlagTypes{NFC_R, NFC_G, NFC_B, MAGNET};

//Leds
#define NUM_OF_LEDS 5
#define LED_PIN 52
