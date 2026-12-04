#include "HardwareSerial.h"
#include "constants.h"
#include "crgb.h"
#include <Adafruit_PN532.h>
#include <Arduino.h>
#include <Arm.h>
#include <Car.h>
#include <Claw.h>
#include <Led.h>
#include <Motor.h>
#include <Radio.h>
#include <ServoJoint.h>
#include <Telescope.h>

Motor left_up = Motor(9, 8);
Motor right_up = Motor(7, 6);
Motor left_down = Motor(12, 13);
Motor right_down = Motor(11, 10);

Motor motors[NUM_OF_MOTORS] = {left_up, right_up, left_down, right_down};

Car car{motors, NUM_OF_MOTORS};

constexpr ServoSpec SF3218MG = {500, 2400, 270, 300};

// Please initialize shoulder first, elbow second
ServoJoint arm_servos[NUM_OF_SERVOS] = {ServoJoint(SF3218MG),
                                        ServoJoint(SF3218MG)};
Arm arm(arm_servos, NUM_OF_SERVOS, BICEP_LENGTH, FOREARM_LENGTH);

// Please initialize wrist first, fingers second
ServoJoint claw_servos[NUM_OF_SERVOS] = {ServoJoint(SF3218MG),
                                         ServoJoint(SF3218MG)};
Claw claw(claw_servos, NUM_OF_SERVOS);

// Telescoping Arm
int lengthTelescope = 420;
Telescope telescope{ServoJoint(SF3218MG), lengthTelescope};

// Debugging LEDs
Led leds(8);

// Sensors
Adafruit_PN532 nfc(-1, -1);
int num_of_sensors;
void initSensors();
void updateSensors(bool*, int);

#if defined(ESP32)
Radio radio{&Serial, 0, 0, true};
#else
Radio radio(&Serial3);
#endif
float controllerData[16];

void printControllerData(bool success);
long unsigned lastPrint = 0;

void setup() {
    Serial.begin(9600);
    Serial.println("Startup");
    // leds.init();
    // initSensors();
    car.init();
    // ServoJoint::initDriver();
    // if(!arm.init()) Serial.println("arm failed to initialize");
    // if(!claw.init()) Serial.println("claw failed to initialize");

    radio.init();
    for (size_t i = 0; i < 16; i++)
        controllerData[i] = 0;
}

void loop() {
    left_up.test(100.0f);
    // car.test();
    // updateSensors(sensorFlags, 5);

    // bool success = radio.update(controllerData);
    // printControllerData(success);
    // if (!success) {
    //     leds.blink(CRGB::Blue, 1000);
    //     Serial.println("Couldn't read controller data");
    //     return;
    // }
    // leds.set(0, CRGB::Red);
    // car.test();
    // car.move(controllerData[1], controllerData[0], controllerData[3]);

    // so far i ac don't know what channels we'll be using soooo...
    // arm.move({controllerData[2], controllerData[4]});
    // printControllerData(success);
}

void initSensors() {
    Serial.println("Starting NFC reader...");
    nfc.begin();
    uint32_t version = nfc.getFirmwareVersion();

    // Check if nfc tag
    if (!version) {
        Serial.println("PN532 not found!");
        while (1)
            ;
    }

    Serial.println("PN532 detected!");

    nfc.SAMConfig();

    Serial.println("Ready to scan NFC cards!");
}

void updateSensors(bool* flags, int num_of_sensors) {
    uint8_t uid[7];
    uint8_t uidLength;

    bool success =
        nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength);

    if (success) {
        Serial.print("Card detected! UID: ");

        flags[RED] = flags[GREEN] = flags[BLUE] = false; // clear each pass

        if (uid[0] == 0x8A)
            flags[RED] = 1;
        else if (uid[0] == 0x14)
            flags[GREEN] = 1;
        else if (uid[0] == 0x43)
            flags[BLUE] = 1;
        else {
            for (uint8_t i = 0; i < uidLength - 1; i++) {
                Serial.print(uid[i], HEX);
            }
        }
        Serial.println();
        delay(1000);
    }
}

void printControllerData(bool success) {
    if (success && millis() - lastPrint > 100) {
        lastPrint = millis();
        for (int i = 0; i < NUMBER_OF_RECEIVER_CHANNELS; i++) {
            Serial.print(controllerData[i]);
            Serial.print('\t');
        }
        Serial.println();
    } else {
        Serial.println("Couldn't read controller");
    }
}
