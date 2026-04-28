#include <WiFi.h>
#include <Firebase_ESP_Client.h>

// 1. Paste your Cloud Credentials here
#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""
#define DATABASE_URL "https://hydroagent-ai--2026-default-rtdb.firebaseio.com/"
#define API_KEY "AIzaSyCCV_xhSo5HnA_EOM3Fq_XNi199xoSdmXA"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

const int sensorPin = 34;
const int valveA = 18; // Green LED
const int valveB = 19; // Red LED

void setup() {
  Serial.begin(115200);
  pinMode(valveA, OUTPUT);
  pinMode(valveB, OUTPUT);

  // Connect to Wokwi Virtual Wi-Fi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) { delay(300); Serial.print("."); }
  Serial.println("\nConnected!");

  // Firebase Configuration
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {
  // Read sensor and map to 0-100%
  int moisture = map(analogRead(sensorPin), 0, 4095, 0, 100);
  
  // Local Logic: Switching Valves
  if (moisture < 30) {
    digitalWrite(valveA, HIGH); digitalWrite(valveB, LOW);
  } else if (moisture >= 30 && moisture < 70) {
    digitalWrite(valveA, LOW); digitalWrite(valveB, HIGH);
  } else {
    digitalWrite(valveA, LOW); digitalWrite(valveB, LOW);
  }

  // Cloud Sync: Send to Firebase
  if (Firebase.ready()) {
    Firebase.RTDB.setInt(&fbdo, "/sensor/moisture", moisture);
    Firebase.RTDB.setString(&fbdo, "/sensor/status", moisture < 70 ? "Irrigating" : "Field Full");
    Serial.println("Cloud Synced: " + String(moisture) + "%");
  }

  delay(5000); // Send data every 5 seconds
}