#include <Wire.h>
#include <PN532_I2C.h>
#include <PN532.h>
#include <NfcAdapter.h>

PN532_I2C pn532_i2c(Wire);
NfcAdapter nfc = NfcAdapter(pn532_i2c);

void setup() {
  Serial.begin(115200);
  delay(1000);
  Wire.begin();
  nfc.begin();
}

void loop() {
  Serial.println("\nApproach an NFC tag to write data.");
  if (nfc.tagPresent()) {
    NdefMessage message = NdefMessage(); 
    String name = "احمد عادل فكري عبدالقادر";
    String spezalice = "كهرباء";
    String level = "الاول";
    String code = "4230372";
    String section = "th15";
    String data = "Name: " + name + ", spezalice: " + spezalice + ", level: " + level + ", Code: " + code + ", section: " + section;
    message.addTextRecord(data);

    bool writeSuccess = nfc.write(message);
    if (writeSuccess) {
      Serial.println("Data written successfully.");
    } else {
      Serial.println("Failed to write data.");
    }
  }
  delay(1000);
}
