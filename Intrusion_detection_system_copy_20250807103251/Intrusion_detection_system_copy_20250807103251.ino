#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <EEPROM.h>

// WiFi credentials
const char* ssid = "Emmy";
const char* password = "ocholae74";

// Telegram settings
#define BOT_TOKEN "8428658689:AAHzPXa5QscnLlGbHe73MZPEFxogWaIxU6Q"
#define CHAT_ID "7923357152" // <-- Replace with your real chat ID

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

// Pins
const int trigPin = 13;
const int echoPin = 12;
const int buzzerPin = 23;
const int redLedPin = 14;
const int blueLedPin = 27;

// System variables
bool systemArmed = false;
bool motionDetected = false;
bool alertSent = false;
bool alertActive = false;

unsigned long lastTelegramCheck = 0;
unsigned long alertStartTime = 0;
const long checkInterval = 1000;
const long alertDuration = 3 * 60 * 1000; // 3 minutes

// LED blinking
unsigned long previousRedMillis = 0;
unsigned long previousBlueMillis = 0;
const long redBlinkInterval = 100;
const long blueBlinkInterval = 1000;
bool redLedState = LOW;
bool blueLedState = LOW;

// EEPROM settings
#define EEPROM_SIZE 1
#define EEPROM_ADDR 0  // Byte 0 stores systemArmed state

// Debounce settings
const int motionTriggerCount = 3;
int motionReadingsInRange = 0;

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(blueLedPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  EEPROM.begin(EEPROM_SIZE);
  systemArmed = EEPROM.read(EEPROM_ADDR);
  Serial.println(systemArmed ? "System restored: ARMED" : "System restored: DISARMED");

  WiFi.begin(ssid, password);
  client.setInsecure();

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  bot.sendMessage(CHAT_ID, "🟢 ESP32 system booted\nSystem is currently " + String(systemArmed ? "🔐 Armed" : "🔓 Disarmed"), "");
}

// Distance measurement
long measureDistanceCM() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);
  return (duration == 0) ? -1 : duration / 58;
}

// Handle motion
void handleMotion(long distance) {
  if (distance > 0 && distance <= 40 && systemArmed && !alertActive) {
    motionReadingsInRange++;
    if (motionReadingsInRange >= motionTriggerCount) {
      motionDetected = true;
    }
  } else {
    motionReadingsInRange = 0;
    motionDetected = false;
  }

  if (motionDetected && !alertSent) {
    alertStartTime = millis();
    alertActive = true;
    alertSent = true;

    bot.sendMessage(CHAT_ID, "🚨 Motion detected at " + String(distance) + "cm! Entry delay started…", "");
    delay(5000); // Delay before full alert

    if (systemArmed) {
      bot.sendMessage(CHAT_ID, "🚨 Intruder alert! System will reset in 3 minutes unless /reset is sent.", "");
    }
  }

  // Handle active alert behavior (LED + buzzer)
  if (alertActive) {
    if (millis() - previousRedMillis >= redBlinkInterval) {
      previousRedMillis = millis();
      redLedState = !redLedState;
      digitalWrite(redLedPin, redLedState);
    }

    digitalWrite(blueLedPin, LOW);

    noTone(buzzerPin);        // reset tone
    tone(buzzerPin, 1000);    // try again

    // Auto-reset after 3 minutes
    if (millis() - alertStartTime >= alertDuration) {
      resetToNormal();
    }
  } else {
    // Normal status
    digitalWrite(redLedPin, LOW);
    noTone(buzzerPin);

    if (millis() - previousBlueMillis >= blueBlinkInterval) {
      previousBlueMillis = millis();
      blueLedState = !blueLedState;
      digitalWrite(blueLedPin, blueLedState);
    }
  }
}

// Reset alert
void resetToNormal() {
  alertSent = false;
  alertActive = false;
  motionDetected = false;
  motionReadingsInRange = 0;
  digitalWrite(redLedPin, LOW);
  noTone(buzzerPin);
  bot.sendMessage(CHAT_ID, "✅ System reset to normal state.", "");
}

// Handle Telegram
void handleTelegramCommands() {
  if (millis() - lastTelegramCheck > checkInterval) {
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);

    while (numNewMessages) {
      for (int i = 0; i < numNewMessages; i++) {
        String text = bot.messages[i].text;

        if (text == "/arm") {
          systemArmed = true;
          EEPROM.write(EEPROM_ADDR, systemArmed);
          EEPROM.commit();
          bot.sendMessage(CHAT_ID, "🔐 System armed", "");
        } else if (text == "/disarm") {
          systemArmed = false;
          EEPROM.write(EEPROM_ADDR, systemArmed);
          EEPROM.commit();
          bot.sendMessage(CHAT_ID, "🔓 System disarmed", "");
        } else if (text == "/status") {
          String state = systemArmed ? "🔐 Armed" : "🔓 Disarmed";
          String alert = alertActive ? "\n🚨 Alert is ACTIVE!" : "\n✅ No active alerts.";
          bot.sendMessage(CHAT_ID, "📡 System is currently " + state + alert, "");
        } else if (text == "/reset") {
          resetToNormal();
        } else {
          bot.sendMessage(CHAT_ID, "❓ Unknown command. Try: /arm, /disarm, /status, /reset", "");
        }
      }

      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }

    lastTelegramCheck = millis();
  }
}

void loop() {
  long distance = measureDistanceCM();
  Serial.println("Distance: " + String(distance) + " cm");

  handleMotion(distance);
  handleTelegramCommands();

  delay(20);  // Short delay for stability
}
