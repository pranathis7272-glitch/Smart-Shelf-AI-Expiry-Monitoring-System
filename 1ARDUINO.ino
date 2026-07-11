#include <WiFi.h>
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>
#define SS_PIN 5
#define RST_PIN 22
MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27,16,2);
#define buzzer 13
#define led 12
const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASS";
void setup() {
  Serial.begin(115200);
  SPI.begin();
  rfid.PCD_Init();
  pinMode(buzzer, OUTPUT);
  pinMode(led, OUTPUT);
  lcd.init();
  lcd.backlight();
  WiFi.begin(ssid,password);
  lcd.setCursor(0,0);
  lcd.print("Connecting WiFi");
  while(WiFi.status()!=WL_CONNECTED){
    delay(500);
  }
  lcd.clear();
  lcd.print("Smart Shelf Ready");
}
void loop() {
  if ( ! rfid.PICC_IsNewCardPresent()) return;
  if ( ! rfid.PICC_ReadCardSerial()) return;
  String uid="";
  for (byte i = 0; i < rfid.uid.size; i++) {
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  lcd.clear();
  if(uid=="A1B2C3D4") {
    lcd.print("Milk");
    lcd.setCursor(0,1);
    lcd.print("2 Days Left");
    digitalWrite(led,HIGH);
    tone(buzzer,1000);
    delay(2000);
    noTone(buzzer);
  }
  else if(uid=="12345678") {
    lcd.print("Bread");
    lcd.setCursor(0,1);
    lcd.print("10 Days Left");
  }
  else {
    lcd.print("Unknown Item");
  }
  delay(3000);
  lcd.clear();
  lcd.print("Scan Product");
}