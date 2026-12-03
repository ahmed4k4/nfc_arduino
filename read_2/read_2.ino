#include <Wire.h>
#include <PN532_I2C.h>
#include <PN532.h>
#include <NfcAdapter.h>
#include <LiquidCrystal.h>

PN532_I2C pn532_i2c(Wire);
NfcAdapter nfc = NfcAdapter(pn532_i2c);
 
const int rs = 7, en = 6, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
unsigned long startMillis;
void setup() {
  Serial.begin(115200);
  delay(500);
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print("Hello");
  delay(1000);
  nfc.begin();
  startMillis = millis();
}
void loop() {
lcd.clear();
lcd.setCursor(16, 0);
lcd.autoscroll();

String myString = "Approach an NFC tag to read data.";
unsigned long startMillis = millis(); // تعريف المتغير للوقت الحالي

for (int i = 0; i < myString.length(); i++)
{
  char character = myString.charAt(i);  
  lcd.print(character);

  // الانتقال إلى الحرف التالي بعد مرور 300 ميلي ثانية
  while (millis() - startMillis < 300) {
    // انتظر حتى يمر الوقت المطلوب
  }
  startMillis = millis(); // تحديث الوقت الحالي
}

lcd.noAutoscroll();


  if (millis() - startMillis >= 500)
  {
    if (nfc.tagPresent())
    {
      NfcTag tag = nfc.read();
      if (tag.hasNdefMessage()) {
        NdefMessage message = tag.getNdefMessage();
        for (int i = 0; i < message.getRecordCount(); i++) {
          NdefRecord record = message.getRecord(i);
          int payloadLength = record.getPayloadLength();
          byte payload[payloadLength];
          record.getPayload(payload);
          String data = "";
          for (int j = 0; j < payloadLength; j++) {
            data += (char)payload[j];
          }
          int commaIndex1 = data.indexOf(',');
          int commaIndex2 = data.indexOf(',', commaIndex1 + 1);
          int commaIndex3 = data.indexOf(',', commaIndex2 + 1);
          int commaIndex4 = data.indexOf(',', commaIndex3 + 1);
  
          String name = data.substring(0, commaIndex1);
          String spezalice = data.substring(commaIndex1 + 1, commaIndex2);
          String level = data.substring(commaIndex2 + 1, commaIndex3);
          String code = data.substring(commaIndex3 + 1, commaIndex4);
          String section = data.substring(commaIndex4 + 1);

          lcd.clear();
          lcd.setCursor(16, 0);
          lcd.autoscroll();
          String myString = "Read successful!";
          for (int i = 0; i < myString.length(); i++) {
            char character = myString.charAt(i);
            if (millis() - startMillis >= 300)
            {
              lcd.print(character);
              startMillis = millis();
            }
          }
          lcd.noAutoscroll();        
        }
      } else {
          lcd.clear();
          lcd.setCursor(16, 0);
          lcd.autoscroll();
          String myString = "NFC tag does not contain NDEF data.";
          for (int i = 0; i < myString.length(); i++) {
            char character = myString.charAt(i);
            if (millis() - startMillis >= 300)
            {
              lcd.print(character);
              startMillis = millis();
            }
          }
          lcd.noAutoscroll();        
      }
      lcd.clear();
    }
    startMillis = millis();
  }
}
