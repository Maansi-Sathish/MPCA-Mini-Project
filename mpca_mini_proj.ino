#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Bluetooth
SoftwareSerial BT(10, 11);

// Storage (5 messages now)
String messages[5];
int msgCount = 0;

String input = "";

void setup() {
  lcd.init();
  lcd.backlight();
  BT.begin(9600);

  lcd.print("Bluetooth Ready");
  delay(2000);
  lcd.clear();
}

void loop() {

  while (BT.available()) {
    char c = BT.read();

    if (c == '#') {
      input.trim();   // remove extra spaces
      processCommand(input);
      input = "";
    } else {
      input += c;
      lcd.setCursor(0, 1);
      lcd.print(input);
    }
  }
}

// PROCESS COMMANDS
void processCommand(String msg) {

  lcd.clear();

  // 🔴 CLEAR ALL
  if (msg.equalsIgnoreCase("CLEAR")) {
    for (int i = 0; i < 5; i++) {
      messages[i] = "";   // clear memory properly
    }
    msgCount = 0;

    lcd.print("All Cleared");
    delay(1500);
    lcd.clear();
    return;
  }

  // 🟢 SHOW ALL
  if (msg.equalsIgnoreCase("SHOW")) {
    if (msgCount == 0) {
      lcd.print("No Messages");
      delay(1500);
      return;
    }

    for (int i = 0; i < msgCount; i++) {
      scrollMessage(messages[i]);
    }
    return;
  }

  // ⭐ PRIORITY
  if (msg.equalsIgnoreCase("PRIORITY")) {
    if (msgCount > 0) {
      scrollMessage(messages[0]);
    } else {
      lcd.print("No Messages");
      delay(1500);
    }
    return;
  }

  // 💾 STORE MESSAGE
  if (msgCount < 5) {
    messages[msgCount] = msg;
    msgCount++;

    lcd.print("Saved!");
  } else {
    lcd.print("Memory Full");
  }

  delay(1500);
}

// SCROLL FUNCTION
void scrollMessage(String msg) {
  String padded = "                " + msg + "                ";
  // 16 spaces added before & after

  for (int i = 0; i < padded.length() - 15; i++) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print(padded.substring(i, i + 16));
    delay(300);
  }
}