#include "Sensors.h"
#include "HardwareSerial.h"

Sensors::Sensors(int magnet_pin): nfcReady(false), magnet_pin(magnet_pin){}

bool Sensors::initNfc(){
    nfc.begin();

    uint32_t versiondata = nfc.getFirmwareVersion();
    if (!versiondata) return false;
    nfcReady = true;

    Serial.print("Found PN532 firmware version: ");
    Serial.println((versiondata >> 16) & 0xFF, DEC);

    nfc.SAMConfig();
    Serial.println("Waiting for NFC card...");

    return nfcReady;
}

void Sensors::updateNfc(){
    uint8_t uid[7];
    uint8_t uidLength;
    uint8_t key[6] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
    uint8_t data[16];

    bool success = nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 50);
    if(!success)
        return;
    Serial.print("Card detected! UID: ");
    for(uint8_t i = 0; i< uidLength -1 ; i++)
        Serial.print(uid[i],HEX);

    Serial.println();

    success = nfc.mifareclassic_AuthenticateBlock(uid, uidLength, 4, 0, key);

    if(!success)
        return;
    Serial.println("Authenticated card");

    for(size_t i=0;i<16;i++)
        data[i] = 0;

    success = nfc.mifareclassic_ReadDataBlock(4, data);

    if(!success)
        return;
    Serial.println("Read card");
    nfc.PrintHexChar(data, 16);
    Serial.println();

    uint8_t vert[4] = { 0x56, 0x45, 0x52, 0x54 };
    uint8_t rouge[5] = {0x52, 0x4F, 0x55, 0x47, 0x45 };
    uint8_t bleu[4] = { 0x42, 0x4C, 0x45, 0x55 };

    for(int i = 0; i < NUM_SENSOR_FLAGS; i++) sensorFlags[i] = 0;

    if(this->containsSubsequence(data, 16, vert, 4))
        sensorFlags[NFC_G] = 1;
    if(this->containsSubsequence(data, 16, rouge, 5))
        sensorFlags[NFC_R] = 1;
    if(this->containsSubsequence(data, 16, bleu, 4))
        sensorFlags[NFC_B] = 1;

}

int Sensors::updateMag(){
  int mag_val = analogRead(magnet_pin);
  sensorFlags[MAGNET] = (mag_val < MAG_LOW || mag_val > MAG_HIGH);
  return mag_val;
}

bool Sensors::init(){
    initMag();
    return initNfc();
}

int Sensors::update(){
  for(int i = 0; i < NUM_SENSOR_FLAGS; i++) sensorFlags[i] = 0;
  if(nfcReady) updateNfc();
  return updateMag();
}

bool Sensors::containsSubsequence(const uint8_t *data, size_t dataLen, const uint8_t *wanted, size_t wantedLen){
    if(dataLen == 0 || dataLen < wantedLen)
        return false;
    for(size_t i=0;i<=dataLen-wantedLen;i++){
        if(memcmp(data + i, wanted, wantedLen) == 0){
            return true;
        }
    }
    return false;
}
