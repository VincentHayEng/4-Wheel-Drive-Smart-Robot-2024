// ELE8941 W24
// Mechanum Wheels and NeoPixel demonstration
// Vincent Haley

#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel pixels(8, 52, NEO_GRB + NEO_KHZ800);

int M1_1A = 2; // front left motor fowards
int M1_2A = 3; // front left motor reverse
int M2_1A = 5; // front right motor forwards
int M2_2A = 6; // front right motor reverse
int M3_1A = 7;  // back left motor forwards
int M3_2A = 8;  // back left motor reverse
int M4_1A = 9;  // back right motor forwards
int M4_2A = 10;  // back right motor reverse

int PWM = 100;

void setup() 
{

  pinMode(M1_1A, OUTPUT); // configuring the motor pins as outputs
  pinMode(M1_2A, OUTPUT);
  pinMode(M2_1A, OUTPUT);  
  pinMode(M2_2A, OUTPUT);
  pinMode(M3_1A, OUTPUT);  
  pinMode(M3_2A, OUTPUT);
  pinMode(M4_1A, OUTPUT);  
  pinMode(M4_2A, OUTPUT);
  
  pixels.begin();

  Serial.begin(9600); // configure Serial I/O ports for 9600 bits per second
}

void loop() {
 delay(5000);
 forward(PWM, 1500);
 stop(1000);
 move_right(PWM, 1500);
 stop(1000);
 reverse(PWM, 1500);
 stop(1000);
 move_left(PWM, 1500);
 stop(1000);
 exit(0);
}

void stop(int time)
{
  analogWrite(M1_1A, LOW);
  analogWrite(M2_1A, LOW);
  analogWrite(M3_1A, LOW);
  analogWrite(M4_1A, LOW);

  analogWrite(M1_2A, LOW);
  analogWrite(M2_2A, LOW);
  analogWrite(M3_2A, LOW);
  analogWrite(M4_2A, LOW);

  for (int i = 0; i < 8; i++)
  {
    pixels.setPixelColor(i, pixels.Color(50, 0, 0));
    pixels.show();
  }

  delay(time);
}

void forward(int PWM, int time)
{
  analogWrite(M1_1A, PWM);
  analogWrite(M2_1A, PWM);
  analogWrite(M3_1A, PWM);
  analogWrite(M4_1A, PWM);

  for (int i = 0; i < 8; i++)
  {
    pixels.setPixelColor(i, pixels.Color(0, 50, 0));
    pixels.show();
  }

  delay(time);
}

void reverse(int PWM, int time)
{
  analogWrite(M1_2A, PWM);
  analogWrite(M2_2A, PWM);
  analogWrite(M3_2A, PWM);
  analogWrite(M4_2A, PWM);

  for (int i = 0; i < 8; i++)
  {
    pixels.setPixelColor(i, pixels.Color(33, 50, 50));
    pixels.show();
  }

  delay(time);
}

void rotate_left(int PWM, int time)
{
  analogWrite(M1_2A, PWM);
  analogWrite(M2_1A, PWM);
  analogWrite(M3_2A, PWM);
  analogWrite(M4_1A, PWM);

  delay(time);
}

void rotate_right(int PWM, int time)
{
  analogWrite(M1_1A, PWM);
  analogWrite(M2_2A, PWM);
  analogWrite(M3_1A, PWM);
  analogWrite(M4_2A, PWM);

  delay(time);
}

void move_left(int PWM, int time)
{
  analogWrite(M1_2A, PWM);
  analogWrite(M2_1A, PWM);
  analogWrite(M3_1A, PWM);
  analogWrite(M4_2A, PWM);

  for (int i = 0; i < 8; i++)
  {
    pixels.setPixelColor(i, pixels.Color(0, 0, 0));
    pixels.show();
  }

  int partial_delay = time / 16;

  for(int i = 0; i < 2; i++)
  {
    for(int i = 0; i < 8; i++)
    {
      pixels.setPixelColor(i, pixels.Color(50, 50, 0));
      pixels.show();
      delay(partial_delay);
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));
      pixels.show();
    }
  }
}

void move_right(int PWM, int time)
{
  analogWrite(M1_1A, PWM + 5);
  analogWrite(M2_2A, PWM + 5);
  analogWrite(M3_2A, PWM);
  analogWrite(M4_1A, PWM);
  
  for (int i = 0; i < 8; i++)
  {
    pixels.setPixelColor(i, pixels.Color(0, 0, 0));
    pixels.show();
  }

  int partial_delay = time / 16;

  for(int i = 0; i < 2; i++)
  {
    for(int i = 7; i > -1; i--)
    {
      pixels.setPixelColor(i, pixels.Color(50, 50, 0));
      pixels.show();
      delay(partial_delay);
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));
      pixels.show();
    }
  }
}

void turn_left(int PWM, int time)
{
  analogWrite(M1_2A, PWM);
  analogWrite(M2_1A, PWM);
  analogWrite(M3_1A, PWM);
  analogWrite(M4_2A, PWM);

  delay(time);
}

void turn_right(int PWM, int time)
{
  analogWrite(M1_1A, PWM);
  analogWrite(M2_2A, PWM);
  analogWrite(M3_2A, PWM);
  analogWrite(M4_1A, PWM);

  delay(time);
}