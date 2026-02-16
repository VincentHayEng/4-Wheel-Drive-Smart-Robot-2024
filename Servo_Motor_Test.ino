#include <Servo.h>
Servo myservo;

void setup() 
{
  myservo.attach(11);
  Serial.begin(9600);
}

void loop() 
{
  myservo.write(0);
  delay(5000);
  myservo.write(180);
  delay(5000);
}
