# ESP32 Motion Alert System with Telegram Integration

This project is a home security system built using an ESP32, an ultrasonic sensor (HC-SR04), and Telegram for real-time intrusion alerts. It monitors motion within 40 cm and alerts the user via Telegram, while providing LED and buzzer feedback.

---

## 🚀 Features

- ✅ Real-time distance measurement using ultrasonic sensor
- 📲 Telegram Bot alerts for:
  - Motion detection
  - System status
  - Intrusion events
- 🔐 Remote arming/disarming via Telegram
- 💾 EEPROM saves armed/disarmed state
- 🚨 Audible and visual alerts (buzzer + LEDs)
- ⏱ Auto-reset system after 3 minutes of alert

---

## 🔧 Hardware Requirements

- ESP32 board
- HC-SR04 ultrasonic sensor
- Buzzer
- Red and Blue LEDs + resistors
- Jumper wires + Breadboard

---

## 📲 Telegram Commands

| Command     | Description                    |
|-------------|--------------------------------|
| `/arm`      | Arm the system                 |
| `/disarm`   | Disarm the system              |
| `/status`   | Check current system status    |
| `/reset`    | Reset the system from alert    |

---

## 🔌 Connections

| Component    | ESP32 Pin |
|--------------|-----------|
| Trigger      | GPIO 13   |
| Echo         | GPIO 12   |
| Buzzer       | GPIO 23   |
| Red LED      | GPIO 14   |
| Blue LED     | GPIO 27   |

---

## ⚙️ Setup

1. Replace the following in code:
   - `ssid` and `password` with your WiFi credentials
   - `BOT_TOKEN` with your Telegram bot token
   - `CHAT_ID` with your Telegram chat ID

2. Install required libraries:
   - `WiFi.h`
   - `WiFiClientSecure.h`
   - `UniversalTelegramBot.h`
   - `EEPROM.h`

3. Upload the code to your ESP32 via Arduino IDE.

---

## 🛡 Security Note

Avoid hardcoding your real Wi-Fi password, bot token, or chat ID in production code. Use environment variables or secure storage.

---

## 📷 Preview

When motion is detected within 40 cm, a Telegram message is sent, a red LED blinks rapidly, and a buzzer sounds for 3 minutes unless reset.

---

## 🧠 Author

Built by **DON MANIA** with ESP32 + Telegram + IoT in mind.

---

## 🧰 License

MIT License
