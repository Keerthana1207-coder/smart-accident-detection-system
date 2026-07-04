# 🚨 Smart Accident Detection & Emergency Alert System

An IoT-based embedded system that detects vehicle accidents in real time using an accelerometer, and automatically sends an SMS with the live GPS location to an emergency contact.

---

## 📌 About the Project

This system continuously monitors sudden changes in acceleration using an MPU6050 sensor. When an impact is detected, a buzzer sounds and a short cancel window is given (to avoid false alarms from bumps/potholes). If not cancelled, the system fetches the current GPS location and sends an SMS alert with a Google Maps link to a pre-configured emergency contact via GSM.

This repo includes **two versions**:
- 🖥️ **Simulation version** (`accident_detection_simulation.ino`) — runs on [Wokwi](https://wokwi.com) with MPU6050 + Buzzer + Button + 16x2 I2C LCD. GPS/GSM steps are simulated (shown on LCD + Serial Monitor) since Wokwi doesn't support those modules.
- 🔌 **Hardware version** (`accident_detection_system.ino`) — for real deployment using actual NEO-6M GPS and SIM800L GSM modules.

---

## ✨ Features

- Real-time impact detection using accelerometer data
- False-alarm prevention with a manual cancel button
- Automatic GPS location fetch on confirmed accident
- SMS alert with live Google Maps location link
- Buzzer + LCD feedback for local awareness
- Fully testable in simulation before building real hardware

---

## 🎮 Live Simulation

https://wokwi.com/projects/468630799181995009

---

## 🛠️ Components Required

| Component | Purpose | Used in |
|---|---|---|
| Arduino Uno | Main controller | Both |
| MPU6050 | Accelerometer/Gyroscope — impact detection | Both |
| 16x2 I2C LCD | Displays live status | Simulation |
| Push Button | Manual cancel for false alarms | Both |
| Buzzer | Audio alert | Both |
| NEO-6M GPS Module | Fetches live location | Hardware only |
| SIM800L GSM Module | Sends SMS alert | Hardware only |
| 9V Battery / Power Bank | Power supply | Hardware only |

---

## 🔌 Circuit Connections — Simulation Version (Wokwi)

| Component | Arduino Pin |
|---|---|
| MPU6050 VCC | 5V |
| MPU6050 GND | GND |
| MPU6050 SCL | A5 |
| MPU6050 SDA | A4 |
| LCD1602 (I2C) VCC | 5V |
| LCD1602 (I2C) GND | GND |
| LCD1602 (I2C) SDA | A4 (shared I2C bus) |
| LCD1602 (I2C) SCL | A5 (shared I2C bus) |
| Buzzer (+) | Pin 9 |
| Buzzer (–) | GND |
| Push Button (leg 1) | Pin 2 |
| Push Button (leg 2) | GND |

**Required Library:** `LiquidCrystal I2C` by Frank de Brabander (install via Library Manager)

---

## 🔌 Circuit Connections — Hardware Version

**MPU6050 → Arduino Uno**
| MPU6050 Pin | Arduino Pin |
|---|---|
| VCC | 5V |
| GND | GND |
| SCL | A5 |
| SDA | A4 |

**NEO-6M GPS → Arduino Uno**
| GPS Pin | Arduino Pin |
|---|---|
| VCC | 5V |
| GND | GND |
| TX | Pin 4 |
| RX | Pin 3 |

**SIM800L GSM → Arduino Uno**
| GSM Pin | Arduino Pin |
|---|---|
| VCC | External 4V regulated supply (⚠️ not 5V from Arduino directly) |
| GND | GND (common with Arduino) |
| TX | Pin 7 |
| RX | Pin 8 |

**Buzzer & Button**
| Component | Arduino Pin |
|---|---|
| Buzzer (+) | Pin 9 |
| Cancel Button | Pin 2 (internal pull-up, other leg to GND) |

⚠️ **Important:** SIM800L draws high current spikes during transmission (up to 2A). Powering it directly from Arduino's 5V pin can cause resets. Use a separate regulated 4V power source with common ground.

**Required Library:** `TinyGPS++` by Mikal Hart (install via Library Manager)

---

## 🚀 How to Run — Simulation (Wokwi)

1. Go to [wokwi.com](https://wokwi.com) and create a new Arduino Uno project
2. Paste the contents of `accident_detection_simulation.ino` into `sketch.ino`
3. Add parts: MPU6050, LCD1602 (I2C), Buzzer, Pushbutton
4. Add the `LiquidCrystal I2C` library via Library Manager
5. Wire components as per the simulation table above
6. Click ▶️ Run — LCD should show "System Ready / Monitoring..."
7. Click the MPU6050 chip and change the accelerometer values suddenly to simulate an impact

## 🚀 How to Run — Real Hardware

1. Wire the components as per the hardware table above
2. Open `accident_detection_system.ino` in Arduino IDE
3. Update the emergency contact number in the code:
   ```cpp
   const char EMERGENCY_NUMBER[] = "+91XXXXXXXXXX";
   ```
4. Install the `TinyGPS++` library
5. Select the correct Board (Arduino Uno) and Port, then upload
6. Open Serial Monitor (9600 baud) to view system status

---

## 🧪 Calibration Note

The `IMPACT_THRESHOLD` value in the code may need adjustment based on your specific MPU6050 orientation and mounting. Test with mild shakes first and tune the threshold using Serial Monitor readings.

---

## 📸 Demo

<img width="1466" height="868" alt="Screenshot (317)" src="https://github.com/user-attachments/assets/97c3371f-6301-43d4-aef2-583e9a826386" />

---

## 🔮 Future Improvements

- Add IoT cloud logging (ThingSpeak/Blynk) for accident history
- Add a mobile app to receive push notifications instead of SMS
- Integrate voice call alert alongside SMS

---

## 👩‍💻 Author

**Keerthana P**
- LinkedIn: [linkedin.com/in/keerthana-p-ece](https://www.linkedin.com/in/keerthana-p-ece)
- Portfolio: [keerthanap-portfolio.vercel.app](https://keerthanap-portfolio.vercel.app)
