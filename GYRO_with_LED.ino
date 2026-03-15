#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;

// LED connected to a PWM pin (Pin 6)
const int LED_PIN = 6; 

void setup(void) {
  Serial.begin(115200); // Fast communication for smooth plotting
  pinMode(LED_PIN, OUTPUT);

  // Initialize MPU
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip");
    while (1) { delay(10); }
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  
  // Print legend for the Serial Plotter (Run once)
  // We will plot Gyro X, Y, Z and the calculated "Force"
  Serial.println("GyroX,GyroY,GyroZ,ForceLevel");
  delay(100);
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // 1. Calculate Rotation Force (Magnitude)
  float x = abs(g.gyro.x);
  float y = abs(g.gyro.y);
  float z = abs(g.gyro.z);
  
  float totalForce = x + y + z;

  // 2. Map Force to LED Brightness (0 to 255)
  // Scaling: 0 to 8.0 rad/s -> 0 to 255 PWM
  int brightness = map(totalForce * 10, 0, 80, 0, 255);

  // Constrain to keep within safe LED limits
  if (brightness > 255) brightness = 255;
  if (brightness < 0) brightness = 0;

  // 3. Update LED
  analogWrite(LED_PIN, brightness);

  // 4. Output Data for Serial Plotter
  // Format: Val1, Val2, Val3, Val4
  Serial.print(g.gyro.x); 
  Serial.print(",");
  Serial.print(g.gyro.y);
  Serial.print(",");
  Serial.print(g.gyro.z);
  Serial.print(",");
  Serial.println(totalForce); // The "Force" line will spike when you shake it

  delay(50); // 50ms delay is good for plotting
}