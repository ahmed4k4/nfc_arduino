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
void loop(void) {
 Serial.println("\nSearching for NFC card/tag\n");
 if (nfc.tagPresent()) {
    NfcTag tag = nfc.read();
    tag.print();
 }
 delay(2000);
}