/*
 * ESP32 Two-Factor Smart Door Lock (MFRC522 RFID + 4x4 Keypad + 16x2 I2C LCD + 12V Solenoid)
 * Open-Source Starter Firmware by Avesh Technologies (https://aveshtech.in)
 * Hardware Kit: https://aveshtech.in/projects/wifi-smart-door-lock-rfid-keypad/
 */

#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

#define SS_PIN     5
#define RST_PIN    27
#define RELAY_PIN  26
#define BUZZER_PIN 25

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);

const String AUTHORIZED_UID = "A1B2C3D4"; // Replace with your tag UID printed on Serial Monitor
const String MASTER_PIN     = "2026";
const unsigned long UNLOCK_MS = 4000;

const byte ROWS = 4, COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {13, 14, 32, 33};
byte colPins[COLS] = {4, 16, 17, 15};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String enteredPin = "";

void beep(int count, int ms) {
  for (int i = 0; i < count; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(ms);
    digitalWrite(BUZZER_PIN, LOW);
    delay(80);
  }
}

void showIdleScreen() {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("AVESH SMART LOCK");
  lcd.setCursor(0, 1); lcd.print("Scan RFID / PIN");
}

void unlockDoor(const char* method) {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("ACCESS GRANTED");
  lcd.setCursor(0, 1); lcd.print(method);
  beep(1, 150);
  digitalWrite(RELAY_PIN, LOW); // Energize 12V solenoid
  delay(UNLOCK_MS);
  digitalWrite(RELAY_PIN, HIGH);
  showIdleScreen();
}

void denyAccess() {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("ACCESS DENIED!");
  lcd.setCursor(0, 1); lcd.print("Invalid Creds");
  beep(3, 120);
  delay(1500);
  showIdleScreen();
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH); // Locked
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  SPI.begin();
  rfid.PCD_Init();
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  showIdleScreen();
  Serial.println("Smart Lock Ready. Tap any RFID card to inspect UID.");
}

void loop() {
  // 1. Check RFID Card
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    String uid = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
      if (rfid.uid.uidByte[i] < 0x10) uid += "0";
      uid += String(rfid.uid.uidByte[i], HEX);
    }
    uid.toUpperCase();
    Serial.println("Scanned RFID UID: " + uid);

    if (uid == AUTHORIZED_UID) {
      unlockDoor("RFID Verified");
    } else {
      denyAccess();
    }
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
  }

  // 2. Check Keypad PIN
  char k = keypad.getKey();
  if (k) {
    beep(1, 35);
    if (k == '*') {
      enteredPin = "";
      showIdleScreen();
    } else if (k == '#') {
      if (enteredPin == MASTER_PIN) {
        unlockDoor("PIN Verified");
      } else {
        denyAccess();
      }
      enteredPin = "";
    } else if (enteredPin.length() < 8) {
      enteredPin += k;
      lcd.clear();
      lcd.setCursor(0, 0); lcd.print("Enter PIN (#=OK)");
      lcd.setCursor(0, 1);
      for (size_t i = 0; i < enteredPin.length(); i++) lcd.print('*');
    }
  }
}
