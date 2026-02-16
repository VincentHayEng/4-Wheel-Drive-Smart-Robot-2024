// ELE8941 W24
// Lab 4 Part 4
// Vincent Haley

int M1_1A = 2; // front left motor fowards
int M1_2A = 3; // front left motor reverse
int M2_1A = 5; // front right motor forwards
int M2_2A = 6; // front right motor reverse
int M3_1A = 7;  // back left motor forwards
int M3_2A = 8;  // back left motor reverse
int M4_1A = 9;  // back right motor forwards
int M4_2A = 10;  // back right motor reverse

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

  Serial.begin(9600);  // configure Serial I/O ports for 9600 bits per second
}

void loop()
{
  delay(5000); // 5 second delay

  forward(150, 670); // move 2 tiles forwards
  stop(2000);

  rotate_left(150, 345); // turn 90 degrees to the left
  stop(2000);


  forward(150, 670); // move 2 tiles forwards
  stop(2000);

  rotate_right(150, 305); // turn 90 degrees to the right
  stop(2000);

  forward(150, 333); // move 1 tile forwards
  stop(2000);
  
  reverse(150, 1100); // move 3 tiles backwards

  stop(1); // stop robot
  while(1); // wait for Arduino reset button to be pushed
}

// functions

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

  delay(time);
}

void forward(int PWM, int time)
{
  analogWrite(M1_1A, PWM);
  analogWrite(M2_1A, PWM);
  analogWrite(M3_1A, PWM);
  analogWrite(M4_1A, PWM);

  delay(time);
}

void reverse(int PWM, int time)
{
  analogWrite(M1_2A, PWM);
  analogWrite(M2_2A, PWM);
  analogWrite(M3_2A, PWM);
  analogWrite(M4_2A, PWM);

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