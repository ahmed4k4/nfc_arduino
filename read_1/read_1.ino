#include <SPI.h>
#include <PN532_SPI.h>
#include <PN532.h>
#include <NfcAdapter.h>
#define SCK_PIN 13
#define MOSI_PIN 11
#define SS_PIN 10
#define MISO_PIN 12
PN532_SPI pn532spi(SPI, SS_PIN);
NfcAdapter nfc = NfcAdapter(pn532spi);
void setup() {
 Serial.begin(115200);
 delay(1000);
 pn532spi.begin();
 nfc.begin();
}
void loop() {
 Serial.println("\nPress the Writing ");
 if (nfc.tagPresent()) {
  NdefMessage message = NdefMessage(); 
  message.addTextRecord("Ahmed4k4Adel4k4");
  // message.addUriRecord("http://arduino.cc");
  bool write = nfc.write(message);
  if (write) {
    Serial.println(" Writing Successful ");
  } else {
    Serial.println(" Writing unsuccessful ");
  }
 }
 delay(2000);
}