#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DHT.h>

const char* ssid = "YOUR_SSID";
const char* password = "  YOUR_PASSWORD";

// Better pin assignments for ESP8266
#define DHTPIN 2        // GPIO2 (D4 on NodeMCU) - better for DHT
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

#define TRIG_PIN 15      // GPIO4 (D2 on NodeMCU) - safe pin
#define ECHO_PIN 13     // GPIO5 (D1 on NodeMCU) - safe pin

ESP8266WebServer server(80);

void setup() {
  Serial.begin(115200);
  Serial.println("\nStarting ESP8266...");
  
  dht.begin();
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP: ");
  Serial.println(WiFi.localIP());
  
  server.on("/", handleRoot);
  server.begin();
  Serial.println("Web server started!");
}

void loop() {
  server.handleClient();
}

void handleRoot() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  float distance = getDistance();

  // Check for sensor errors
  if (isnan(temperature) || isnan(humidity)) {
    temperature = -999;
    humidity = -999;
  }

  String html = "<!DOCTYPE html><html><head>";
  html += "<meta http-equiv='refresh' content='2'/>";
  html += "<title>ESP8266 Sensor Dashboard</title>";
  html += "<style>body{font-family:Arial;margin:40px;} h1{color:#333;}</style>";
  html += "</head><body>";
  html += "<h1>ESP8266 Sensor Readings</h1>";
  
  if (temperature == -999) {
    html += "<p><strong>Temperature:</strong> Error reading sensor</p>";
    html += "<p><strong>Humidity:</strong> Error reading sensor</p>";
  } else {
    html += "<p><strong>Temperature:</strong> " + String(temperature) + " °C</p>";
    html += "<p><strong>Humidity:</strong> " + String(humidity) + " %</p>";
  }
  
  html += "<p><strong>Distance:</strong> " + String(distance) + " cm</p>";
  html += "<hr><p><small>Last updated: Auto-refresh every 2 seconds</small></p>";
  html += "</body></html>";
  
  server.send(200, "text/html", html);
}

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  
  if (duration == 0) {
    return -1; // Timeout error
  }
  
  float distance_cm = duration * 0.034 / 2;
  return distance_cm;
}