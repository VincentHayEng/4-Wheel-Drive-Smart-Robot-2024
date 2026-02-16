const int trig_pin = 22;
const int echo_pin = 23;
long duration;
float duration_f;
float distance_cm;

void setup() 
{
  pinMode(trig_pin, OUTPUT);
  pinMode(echo_pin, INPUT);
  Serial.begin(9600);
}

void loop() 
{
  read_distance();
  delay(1000);
}

float read_distance()
{
  digitalWrite(trig_pin, LOW);
  delayMicroseconds(2);
  digitalWrite(trig_pin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig_pin, LOW);
  duration = pulseIn(echo_pin, HIGH);

  duration_f = duration * 1.0;
  distance_cm = duration * 0.0343 / 2.0;

  Serial.print(duration); Serial.print(" us ");
  Serial.print(distance_cm); Serial.println(" cm ");

  return;
}