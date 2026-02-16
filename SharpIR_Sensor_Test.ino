
#include <SharpIR.h>

#define IR_pin A3
#define model 1080

int distance_cm;

SharpIR IR_sensor = SharpIR(IR_pin, model);

void setup() 
{
  Serial.begin(9600);
}

void loop() 
{
  int A3_int = analogRead(A3);
  float ir_v = A3_int * (5.0 / 1023);
  distance_cm = IR_sensor.distance();
  Serial.print("Distance (IR): ");
  Serial.print(distance_cm);
  Serial.println(" cm  ");
  // Serial.print("Vin = ");
  // Serial.println(ir_v);
  delay(500);
}

