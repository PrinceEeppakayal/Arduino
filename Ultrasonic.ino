const int TRIG_PIN = 2;  
const int ECHO_PIN = 4; 
const int LED_PIN  = 13; 

const int THRESHOLD = 50; 

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("System Initialized...");
}

void loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);
  float distance = duration * 0.0343 / 2;

  // FIX: Ignore "0" readings which are usually errors/out of range
  if (distance == 0) {
    Serial.println("Reading Error (0) - Ignored");
  } 
  else {
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (distance < THRESHOLD) {
      digitalWrite(LED_PIN, HIGH);
      Serial.println("!!! Intruder Detected !!!");
    } else {
      digitalWrite(LED_PIN, LOW);
    }
  }
  delay(500); 
}