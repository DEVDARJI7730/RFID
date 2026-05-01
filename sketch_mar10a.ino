#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

// ---------------- PINS ----------------
#define SS_PIN 10
#define RST_PIN 9
#define YELLOW_LED 4
#define GREEN_LED 5
#define BUZZER 6

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS3231 rtc;

// ---------------- PERSON STRUCT ----------------
struct Person {
  const char* name;
  byte uid[4];
  bool present;
  DateTime entryTime;
};

// ---------------- DATABASE ----------------
Person people[] = {
  {"Harshil", {0xEC,0xD8,0x0F,0x05}, false},
  {"Krish",   {0x63,0x02,0xA7,0x14}, false},
  {"Dev",     {0x73,0xE6,0xC2,0x14}, false},
  {"Sujal",   {0x43,0xFC,0xBA,0x14}, false},
  {"Parth",   {0x83,0x82,0xA7,0x14}, false},
  {"Rishi",   {0xE3,0x7E,0xBF,0x14}, false}
};

const int totalPeople = sizeof(people) / sizeof(people[0]);

// ---------------- SETUP ----------------
void setup() {

  Serial.begin(9600);

  Serial.println("-------------------------------------------------------------------");
  Serial.println("| Name     | Status | Time       | Exit Time  | Total (Min) |");
  Serial.println("-------------------------------------------------------------------");

  SPI.begin();
  rfid.PCD_Init();
  Wire.begin();
  rtc.begin();

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();

  // Welcome Screen
  lcd.clear();
  lcd.setCursor(3,0);
  lcd.print("Welcome to");
  lcd.setCursor(4,1);
  lcd.print("AttendX");
  delay(3000);

  showMainScreen();
}

// ---------------- LOOP ----------------
void loop() {

  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  for (int i = 0; i < totalPeople; i++) {
    if (matchUID(people[i].uid)) {
      handlePerson(people[i]);
      break;
    }
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

// ---------------- HANDLE ENTRY / EXIT ----------------
void handlePerson(Person &p) {

  DateTime now = rtc.now();

  // Buzzer Beep
  digitalWrite(BUZZER, HIGH);
  delay(80);
  digitalWrite(BUZZER, LOW);

  lcd.clear();

  // ================= ENTRY =================
  if (!p.present) {

    p.present = true;
    p.entryTime = now;

    digitalWrite(GREEN_LED, HIGH);
    delay(300);
    digitalWrite(GREEN_LED, LOW);

    lcd.setCursor(0,0);
    lcd.print(p.name);

    lcd.setCursor(0,1);
    lcd.print("In: ");
    lcd.print(formatTime(now));

    // ----- SERIAL PRINT ENTRY -----
    Serial.print("| ");
    Serial.print(p.name);
    printSpaces(p.name, 8);

    Serial.print(" | IN     | ");
    Serial.print(formatTime(now));
    printSpaces(formatTime(now), 10);

    Serial.print(" | ----       | ----        |");
    Serial.println();
    Serial.println("-------------------------------------------------------------------");
  }

  // ================= EXIT =================
  else {

    p.present = false;
    int totalMin = (now.unixtime() - p.entryTime.unixtime()) / 60;

    digitalWrite(YELLOW_LED, HIGH);
    delay(300);
    digitalWrite(YELLOW_LED, LOW);

    lcd.setCursor(0,0);
    lcd.print(p.name);

    lcd.setCursor(0,1);
    lcd.print("Out:");
    lcd.print(formatTime(now));

    // ----- SERIAL PRINT EXIT -----
    Serial.print("| ");
    Serial.print(p.name);
    printSpaces(p.name, 8);

    Serial.print(" | OUT    | ");
    Serial.print(formatTime(p.entryTime));
    printSpaces(formatTime(p.entryTime), 10);

    Serial.print(" | ");
    Serial.print(formatTime(now));
    printSpaces(formatTime(now), 10);

    Serial.print(" | ");
    Serial.print(totalMin);
    printSpaces(String(totalMin), 11);
    Serial.print(" |");

    Serial.println();
    Serial.println("-------------------------------------------------------------------");
  }

  delay(1200);
  showMainScreen();
}

// ---------------- MAIN SCREEN ----------------
void showMainScreen() {
  lcd.clear();
  lcd.setCursor(2,0);
  lcd.print("::Welcome::");
  lcd.setCursor(1,1);
  lcd.print("Scan Your Card");
}

// ---------------- UID MATCH ----------------
bool matchUID(byte card[]) {
  for (byte i = 0; i < 4; i++) {
    if (rfid.uid.uidByte[i] != card[i]) return false;
  }
  return true;
}

// ---------------- TIME FORMAT ----------------
String formatTime(DateTime t) {

  int h = t.hour();
  int m = t.minute();
  String ampm = "AM";

  if (h >= 12) ampm = "PM";
  if (h == 0) h = 12;
  if (h > 12) h -= 12;

  String s = "";
  s += String(h);
  s += ":";
  if (m < 10) s += "0";
  s += String(m);
  s += " ";
  s += ampm;

  return s;
}

// ---------------- TABLE SPACING ----------------
void printSpaces(String text, int width) {
  for (int i = text.length(); i < width; i++) {
    Serial.print(" ");
  }
}