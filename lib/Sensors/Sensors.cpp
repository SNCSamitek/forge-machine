#include "Sensors.h"


Sensors::Sensors(int magnet_pin): magnet_pin(magnet_pin){}

void Sensors::initNfc(){    
    nfc.begin();

    uint32_t versiondata = nfc.getFirmwareVersion();
    if (!versiondata) {
        Serial.println("PN532 not found. Check wiring and interface mode switch.");
        while (1);
    }
    Serial.print("Found PN532 firmware version: ");
    Serial.println((versiondata >> 16) & 0xFF, DEC);

    nfc.SAMConfig();
    Serial.println("Waiting for NFC card...");
}

void Sensors::updateNfc(){
  uint8_t uid[7];
  uint8_t uidLength;

  bool success = nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 50);
  if (success) {
    Serial.print("Card detected! UID: ");

    if(uid[1]==0x2B) sensorFlags[NFC_R] = 1;
    else if(uid[1]==0xBB) sensorFlags[NFC_G] = 1;
    else if(uid[1]==0xD2) sensorFlags[NFC_B] = 1;
    else{

        for(uint8_t i = 0; i< uidLength -1 ; i++) 
            Serial.print(uid[i],HEX);
    }
    Serial.println();
  }
}

int Sensors::updateMag(){
  int mag_val = analogRead(magnet_pin);
  sensorFlags[MAGNET] = (mag_val < MAG_LOW || mag_val > MAG_HIGH);
  return mag_val;
}

void Sensors::init(){  
    initMag();
    initNfc();
}

int Sensors::update(){
  for(int i = 0; i < NUM_SENSOR_FLAGS; i++) sensorFlags[i] = 0;
  updateNfc();
  return updateMag();
}
