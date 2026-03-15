#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <LiquidCrystal_I2C.h>

char ssid[] = "YOUR_SSID";
char pass[] = "YOUR_PASSWORD";

// HC-SR04 pins
#define TRIG_PIN 15
#define ECHO_PIN 13


// Tank configuration
float tankHeight = 21;  // in cm, change as per your tank
float lowLevelThreshold = 20.0;     // below this %, show "LOW"
float highLevelThreshold = 90.0;    // above this %, show "ALMOST FULL"

// Blynk Virtual Pin
#define WATERLEVEL_VPIN V1

float duration_us, distance;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // measure duration of pulse from ECHO pin
  duration_us = pulseIn(ECHO_PIN, HIGH);

  // calculate the distance
  distance = 0.017 * duration_us;
  float waterLevel = ((tankHeight - distance) / tankHeight) * 100.0;

  // Clamp values
  if (waterLevel < 0) waterLevel = 0;
  if (waterLevel > 100) waterLevel = 100;

  // Print to Serial
  Serial.print("Distance: "); Serial.print(distance); Serial.print(" cm, ");
  Serial.print("Water Level: "); Serial.print(waterLevel); Serial.println(" %");

  // Send to Blynk
  Blynk.virtualWrite(WATERLEVEL_VPIN, waterLevel);
  delay(1000);  // 1 sec delay
}
