#include <Arduino.h>
#include "constants.h"

enum Mode{POSITIONAL, CONTINUOUS};
void sendCommand(const byte* cmd, size_t len, unsigned long waitMs);
void changeGoBildaMode(Mode mode);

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