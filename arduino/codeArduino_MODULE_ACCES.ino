#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// =========================
// Pins
// =========================
#define SS_PIN       10   // RC522 SDA
#define RST_PIN      9    // RC522 RST
#define SERVO_PIN    6
#define GREEN_LED    4
#define RED_LED      5

// =========================
// Objects
// =========================
MFRC522 rfid(SS_PIN, RST_PIN);
Servo gateServo;


LiquidCrystal_I2C lcd(0x27, 16, 2);

// =========================
// Globals
// =========================
String lastUID = "";
unsigned long lastScanTime = 0;
const unsigned long scanCooldown = 3000;   // éviter répétition rapide
const unsigned long qtResponseTimeout = 7000; // délai attente Qt

// =========================
// Helper functions
// =========================
void resetOutputs()
{
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  gateServo.write(0); /
}

void showWelcome()
{
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Welcome to BORT");
  lcd.setCursor(0, 1);
  lcd.print("Put your card...");
}

void showChecking()
{
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Card detected");
  lcd.setCursor(0, 1);
  lcd.print("Checking...");
}

void showDenied()
{
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
  gateServo.write(0);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WARNING");
  lcd.setCursor(0, 1);
  lcd.print("ACCESS DENIED");
}

void showBlocked(String username)
{
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  gateServo.write(0);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(trimTo16(username));
  lcd.setCursor(0, 1);
  lcd.print("Account blocked");
}

void showGranted(String username, String hoursText)
{
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(trimTo16(username));
  lcd.setCursor(0, 1);
  lcd.print(trimTo16("Hours: " + hoursText));

  // ouverture servo
  gateServo.write(90);
  delay(3000);
  gateServo.write(0);
}

String uidToString(MFRC522::Uid *uid)
{
  String result = "";

  for (byte i = 0; i < uid->size; i++)
  {
    if (uid->uidByte[i] < 0x10)
      result += "0";

    result += String(uid->uidByte[i], HEX);

    if (i < uid->size - 1)
      result += " ";
  }

  result.toUpperCase();
  return result;
}

String trimTo16(String text)
{
  if (text.length() > 16)
    return text.substring(0, 16);
  return text;
}

String readQtResponse(unsigned long timeoutMs)
{
  unsigned long start = millis();
  String response = "";

  while (millis() - start < timeoutMs)
  {
    while (Serial.available() > 0)
    {
      char c = Serial.read();

      if (c == '\n')
      {
        response.trim();
        return response;
      }
      else
      {
        response += c;
      }
    }
  }

  return "";
}

void handleQtResponse(String response)
{
  response.trim();

  if (response.length() == 0)
  {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("No response");
    lcd.setCursor(0, 1);
    lcd.print("from Qt");
    delay(2000);
    return;
  }

  if (response == "DENIED")
  {
    showDenied();
    delay(2500);
    return;
  }

  if (response.startsWith("BLOCKED|"))
  {
    int firstSep = response.indexOf('|');
    String username = response.substring(firstSep + 1);
    username.trim();

    showBlocked(username);
    delay(2500);
    return;
  }

  if (response.startsWith("GRANTED|"))
  {
    int firstSep = response.indexOf('|');
    int secondSep = response.indexOf('|', firstSep + 1);

    if (firstSep != -1 && secondSep != -1)
    {
      String username = response.substring(firstSep + 1, secondSep);
      String hoursText = response.substring(secondSep + 1);

      username.trim();
      hoursText.trim();

      showGranted(username, hoursText);
      delay(1500);
      return;
    }
  }

  // si la réponse n'est pas reconnue
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Invalid Qt cmd");
  delay(2000);
}

// =========================
// Setup
// =========================
void setup()
{
  Serial.begin(9600);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  gateServo.attach(SERVO_PIN);
  gateServo.write(0);

  lcd.init();
  lcd.backlight();

  SPI.begin();
  rfid.PCD_Init();

  resetOutputs();
  showWelcome();
}

// =========================
// Loop
// =========================
void loop()
{
  // S'il n'y a pas de nouvelle carte
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
  {
    return;
  }

  String currentUID = uidToString(&rfid.uid);

  // anti-répétition trop rapide
  if (currentUID == lastUID && (millis() - lastScanTime < scanCooldown))
  {
    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();
    return;
  }

  lastUID = currentUID;
  lastScanTime = millis();

  resetOutputs();
  showChecking();

  // Envoi UID à Qt
  Serial.print("UID:");
  Serial.println(currentUID);

  // Attendre réponse Qt
  String qtReply = readQtResponse(qtResponseTimeout);

  // Traiter réponse
  handleQtResponse(qtReply);

  // Fin RFID
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  resetOutputs();
  showWelcome();
}
