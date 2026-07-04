/*
  ============================================================
  Smart Accident Detection & Emergency Alert System
  ============================================================
  Author  : Keerthana P
  Board   : Arduino Uno
  Sensors : MPU6050 (Accelerometer), NEO-6M (GPS), SIM800L (GSM)

  Working:
  1. MPU6050 continuously monitors acceleration.
  2. If a sudden impact is detected, the buzzer sounds and a
     10-second cancel window starts (to avoid false alarms).
  3. If not cancelled, GPS location is fetched.
  4. GSM module sends an SMS with a Google Maps link to the
     configured emergency contact number.

  Required Libraries (Install via Arduino IDE Library Manager):
  - TinyGPS++ (by Mikal Hart)
  ============================================================
*/

#include <Wire.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>

// ---------------- Pin Configuration ----------------
#define MPU_ADDR 0x68
#define BUZZER_PIN 9
#define CANCEL_BUTTON_PIN 2

SoftwareSerial gpsSerial(4, 3);   // RX, TX -> connect to NEO-6M GPS TX/RX
SoftwareSerial gsmSerial(7, 8);   // RX, TX -> connect to SIM800L GSM TX/RX

TinyGPSPlus gps;

// ---------------- Configuration ----------------
const long IMPACT_THRESHOLD = 15000;            // Adjust after testing your setup
const unsigned long CANCEL_WINDOW_MS = 10000;   // 10 sec window to cancel false alarm
const char EMERGENCY_NUMBER[] = "+91XXXXXXXXXX"; // <-- IMPORTANT: update with real number

int16_t ax, ay, az;
long baseMagnitude = 0;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  mpuInit();

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(CANCEL_BUTTON_PIN, INPUT_PULLUP);

  gpsSerial.begin(9600);
  gsmSerial.begin(9600);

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
    return;
  }

  Serial.println("No cancellation. Fetching GPS location...");
  String locationLink = getGPSLocation();

  Serial.println("Sending emergency SMS...");
  sendSMS(locationLink);
}

// ---------------- MPU6050 Functions ----------------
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

// ---------------- GPS Functions ----------------
String getGPSLocation() {
  gpsSerial.listen();
  unsigned long start = millis();
  bool fixFound = false;

  while (millis() - start < 15000) { // wait up to 15 sec for GPS fix
    while (gpsSerial.available() > 0) {
      if (gps.encode(gpsSerial.read())) {
        if (gps.location.isValid()) {
          fixFound = true;
          break;
        }
      }
    }
    if (fixFound) break;
  }

  if (fixFound) {
    String link = "https://maps.google.com/?q=" + String(gps.location.lat(), 6) + "," + String(gps.location.lng(), 6);
    Serial.println(link);
    return link;
  } else {
    Serial.println("GPS fix not found.");
    return "Location unavailable";
  }
}

// ---------------- GSM Functions ----------------
void sendSMS(String message) {
  gsmSerial.listen();
  delay(500);

  gsmSerial.println("AT");
  delay(500);
  gsmSerial.println("AT+CMGF=1"); // Set SMS text mode
  delay(500);
  gsmSerial.println("AT+CMGS=\"" + String(EMERGENCY_NUMBER) + "\"");
  delay(500);
  gsmSerial.print("Accident detected! Location: ");
  gsmSerial.print(message);
  delay(200);
  gsmSerial.write(26); // Ctrl+Z sends the SMS
  delay(3000);

  Serial.println("SMS sent.");
}
