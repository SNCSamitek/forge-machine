#pragma once

#define NUM_OF_MOTORS 4
enum MotorIndex { LU, RU, LD, RD };

enum MovesIndex { VX, VY, ROT };
#define NUMBER_OF_RECEIVER_CHANNELS 16

const float FOREARM_LENGTH = 10.0f;
const float BICEP_LENGTH = 10.0f;
enum { shoulderAngle, elbowAngle };

const int SERVO_FREQ = 50;
const int NUM_OF_SERVOS = 2;

#define NUM_SENSOR_FLAGS 4
#define NUM_OF_LEDS 5
#define LED_PIN 5
enum FlagTypes{NFC_R, NFC_G, NFC_B, MAGNET, SERIAL_CONNECTED};