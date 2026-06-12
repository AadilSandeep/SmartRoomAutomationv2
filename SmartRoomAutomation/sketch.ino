// 1. BLYNK CREDENTIALS (REPLACE WITH YOURS)
#define BLYNK_TEMPLATE_ID "TMPL30leggvba"
#define BLYNK_TEMPLATE_NAME "home automation"
#define BLYNK_AUTH_TOKEN "184ZG1wDAOsrSRHQekdlyYH2TdEaDJQ2"

// 2. LIBRARIES
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// 3. WIFI CREDENTIALS (Wokwi uses these specific test credentials)
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

// 4. PIN DEFINITIONS
#define DHTPIN 15         // DHT22 Data pin
#define DHTTYPE DHT22     // Sensor type
#define LDR_PIN 34        // LDR Analog pin
#define LIGHT_LED_PIN 2   // Blue LED for Room Light
#define FAN_LED_PIN 4     // Red LED for Fan
#define BUZZER_PIN 5      // Buzzer pin

// 5. INITIALIZE SENSOR & TIMER
DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// 6. THRESHOLDS
const float TEMP_THRESHOLD = 30.0; // 30 degrees Celsius
const int LDR_THRESHOLD = 2000;    // Adjust based on testing (0 = bright, 4095 = dark)

void setup() {
  // Start Serial Monitor
  Serial.begin(115200);
  
  // Configure Output Pins
  pinMode(LIGHT_LED_PIN, OUTPUT);
  pinMode(FAN_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LDR_PIN, INPUT);

  // Initialize sensors and Blynk
  dht.begin();
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Setup a timer to run the sensor function every 2 seconds (2000 ms)
  timer.setInterval(2000L, processHomeAutomation);
}

void processHomeAutomation() {
  // --- A. READ SENSORS ---
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int ldrValue = analogRead(LDR_PIN);

  // Check if DHT read failed
  if (isnan(t) || isnan(h)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // Print values for debugging
  Serial.print("Temp: "); Serial.print(t); Serial.print("°C | ");
  Serial.print("Hum: "); Serial.print(h); Serial.print("% | ");
  Serial.print("LDR Value: "); Serial.println(ldrValue);

  // --- B. LIGHTING LOGIC (LDR) ---
  int lightStatus = 0;
  if (ldrValue > LDR_THRESHOLD) {
    // Room is dark
    digitalWrite(LIGHT_LED_PIN, HIGH);
    lightStatus = 1;
    Serial.println("-> It's Dark. Room Light ON.");
  } else {
    // Room is bright
    digitalWrite(LIGHT_LED_PIN, LOW);
    lightStatus = 0;
    Serial.println("-> It's Bright. Room Light OFF.");
  }

  // --- C. TEMPERATURE LOGIC (DHT22) ---
  int fanStatus = 0;
  if (t > TEMP_THRESHOLD) {
    // Too hot!
    digitalWrite(FAN_LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);
    fanStatus = 1;
    Serial.println("-> High Temp! Fan ON, Buzzer ALARM!");
  } else {
    // Temperature normal
    digitalWrite(FAN_LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
    fanStatus = 0;
  }

  // --- D. SEND DATA TO BLYNK ---
  Blynk.virtualWrite(V0, t);             // Send Temperature
  Blynk.virtualWrite(V1, h);             // Send Humidity
  Blynk.virtualWrite(V2, lightStatus);   // Send Light LED Status (0 or 1)
  Blynk.virtualWrite(V3, fanStatus);     // Send Fan Status (0 or 1)
}

void loop() {
  Blynk.run(); // Maintains cloud connection
  timer.run(); // Keeps the timer running
}