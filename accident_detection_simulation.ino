/*
  ============================================================
  Smart Accident Detection & Emergency Alert System
  ---- SIMULATION VERSION (for Wokwi, with LCD Display) ----
  ============================================================
  Author  : Keerthana P
  Board   : Arduino Uno
  Sensors : MPU6050 (Accelerometer), Buzzer, Push Button
  Display : 16x2 I2C LCD

  NOTE: Wokwi's default parts library does not include GPS/GSM
  modules, so this version SIMULATES the GPS fetch and SMS send
  steps -- shown both on the LCD and Serial Monitor. The
  impact-detection logic itself is fully real and testable.
  For the real hardware build, use accident_detection_system.ino
  (with actual NEO-6M + SIM800L).

  Required Library (Arduino IDE / Wokwi Library Manager):
  - LiquidCrystal I2C (by Frank de Brabander)

  Working:
  1. MPU6050 continuously monitors acceleration.
  2. If a sudden impact is detected, buzzer + LCD alert show,
     with a 10-second cancel window (avoid false alarms).
  3. If not cancelled, GPS location fetch is simulated.
  4. SMS sending is simulated, shown on LCD + Serial Monitor.
  ============================================================
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------------- Pin Configuration ----------------
#define MPU_ADDR 0x68
#define BUZZER_PIN 9
#define CANCEL_BUTTON_PIN 2

LiquidCrystal_I2C lcd(0x27, 16, 2); // I2C address 0x27, 16 columns, 2 rows

// ---------------- Configuration ----------------
const long IMPACT_THRESHOLD = 15000;            // Adjust after testing your setup
const unsigned long CANCEL_WINDOW_MS = 10000;   // 10 sec window to cancel false alarm
const char EMERGENCY_NUMBER[] = "+91XXXXXXXXXX"; // update with real number

int16_t ax, ay, az;
long baseMagnitude = 0;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  mpuInit();

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(CANCEL_BUTTON_PIN, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  lcd.setCursor(0, 1);
  lcd.print("Monitoring...");

  Serial.println("System ready. Monitoring for impact...");
  baseMagnitude = readAccelMagnitude();
}

void loop() {
  long currentMagnitude = readAccelMagnitude();
  long delta = abs(currentMagnitude - baseMagnitude);

  if (delta > IMPACT_THRESHOLD) {
    Serial.println("Impact detected!");
    handlePossibleAccident();
  }

  baseMagnitude = currentMagnitude;
  delay(100);
}

void handlePossibleAccident() {
  digitalWrite(BUZZER_PIN, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("IMPACT DETECTED!");
  lcd.setCursor(0, 1);
  lcd.print("Cancel? Press BTN");

  Serial.println("Buzzer ON. Press the cancel button within 10 sec if this is a false alarm.");

  unsigned long startTime = millis();
  bool cancelled = false;

  while (millis() - startTime < CANCEL_WINDOW_MS) {
    if (digitalRead(CANCEL_BUTTON_PIN) == LOW) {
      cancelled = true;
      break;
    }
  }

  digitalWrite(BUZZER_PIN, LOW);

  if (cancelled) {
    Serial.println("Alert cancelled by user.");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Alert Cancelled");
    delay(2000);
    resetToMonitoring();
    return;
  }

  Serial.println("No cancellation received. Confirmed accident.");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Accident Confirmd");

  String locationLink = getGPSLocation();   // simulated
  sendSMS(locationLink);                    // simulated

  delay(2000);
  resetToMonitoring();
}

void resetToMonitoring() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  lcd.setCursor(0, 1);
  lcd.print("Monitoring...");
}

// ---------------- MPU6050 Functions (REAL) ----------------
void mpuInit() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); // Power management register
  Wire.write(0);    // Wake up MPU6050
  Wire.endTransmission(true);
}

long readAccelMagnitude() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); // Starting register for accel data
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 6, true);

  ax = Wire.read() << 8 | Wire.read();
  ay = Wire.read() << 8 | Wire.read();
  az = Wire.read() << 8 | Wire.read();

  return abs((long)ax) + abs((long)ay) + abs((long)az);
}

// ---------------- SIMULATED GPS Function ----------------
String getGPSLocation() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Fetching GPS...");
  Serial.println("Fetching GPS location... (simulated)");
  delay(1500); // simulate time taken to get a fix

  // Mock coordinates (replace with real gps.location.lat()/lng() on hardware)
  String link = "https://maps.google.com/?q=11.234567,78.123456";
  Serial.println("Location acquired: " + link);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Location Found");
  return link;
}

// ---------------- SIMULATED GSM Function ----------------
void sendSMS(String message) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Sending SMS...");
  Serial.println("Connecting to GSM network... (simulated)");
  delay(1000);
  Serial.println("Sending SMS to " + String(EMERGENCY_NUMBER) + "...");
  delay(1000);
  Serial.println("SMS content: Accident detected! Location: " + message);
  delay(500);
  Serial.println("SMS sent successfully. (simulated)");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SMS Sent!");
  lcd.setCursor(0, 1);
  lcd.print("Help is coming");
}
