// ELE8941 W24
// Vincent Haley
// Lab 8

/******************************************************************************
Basic_Readings.ino

https://github.com/sparkfun/SparkFun_Qwiic_6DoF_LSM6DSO
https://github.com/sparkfun/SparkFun_Qwiic_6DoF_LSM6DSO_Arduino_Library

Description:
Most basic example of use.

Example using the LSM6DSO with basic settings.  This sketch collects Gyro and
Accelerometer data every second, then presents it on the serial monitor.

Development environment tested:
Arduino IDE 1.8.2

This code is released under the [MIT License](http://opensource.org/licenses/MIT).
Please review the LICENSE.md file included with this example. If you have any questions 
or concerns with licensing, please contact techsupport@sparkfun.com.
Distributed as-is; no warranty is given.
******************************************************************************/

#include "SparkFunLSM6DSO.h"
#include "Wire.h"
//#include "SPI.h"

// int green_led_accel = 24;
// int yellow_led_gyro = 25;

LSM6DSO myIMU; //Default constructor is I2C, addr 0x6B

void setup() {

  // pinMode(OUTPUT, 24);
  // pinMode(OUTPUT, 25);

  // digitalWrite(24, LOW);
  // digitalWrite(25, LOW);

  Serial.begin(9600);
  delay(500); 
  
  Wire.begin();
  delay(10);
  if( myIMU.begin() )
    Serial.println("Ready.");
  else { 
    Serial.println("Could not connect to IMU.");
    Serial.println("Freezing");
  }

  if( myIMU.initialize(BASIC_SETTINGS) )
    Serial.println("Loaded Settings.");

}

float zAccel;
float yAccel;


void loop()
{
  zAccel = myIMU.readFloatAccelZ();
    yAccel = myIMU.readFloatAccelY();

  //Accelerometer
  // Serial.print("X = ");
  // Serial.print(myIMU.readFloatAccelX(), 3); Serial.print("\t");
  Serial.print("Y = ");
  Serial.print(yAccel, 3); Serial.print("\t");
  Serial.print("Z = ");
  Serial.println(zAccel, 3);

  unsigned long now = micros();
  float dt = (now - lastTime) / 1000000.0;   // convert µs → seconds
  lastTime = now;

// Example: read gyro X axis (deg/sec)
  gyroXrate = readGyroX();   // <--- replace with your gyro read function

// Integrate: angle = ∫ rate dt
  angleX += gyroXrate * dt;
  //Gyroscope
  // Serial.print("X = ");
  // Serial.print(myIMU.readFloatGyroX(), 0); Serial.print("\t");
  // Serial.print("Y = ");
  // Serial.print(myIMU.readFloatGyroY(), 0); Serial.print("\t");
  // Serial.print("Z = ");
  // Serial.println(myIMU.readFloatGyroZ(), 0);

  angleAccel = atan2(yAccel/zAccel);

angle = (angleX * 0.98) + (angleAccel *)
  if (zAccel < 0.95)
  {
    if (yAccel <= 0)
    {
      digitalWrite(2, HIGH);
      digitalWrite(6, HIGH);
    }
    else 
    {
      digitalWrite(3, HIGH);
      digitalWrite(5, HIGH);
    }
  }
  else
  {
    digitalWrite(2, LOW);
    digitalWrite(6, LOW);
    digitalWrite(3, LOW);
    digitalWrite(5, LOW);
  }

  
}
