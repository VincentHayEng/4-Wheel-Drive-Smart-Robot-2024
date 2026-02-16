// ELE8941 W24
// Lab 7
// Vincent Haley

#include <SharpIR.h>
#include <Servo.h>
Servo myservo;

#define IR_right A4
#define IR_left A3
#define model 1080

int servo_pin = 11; // servo will use pin 11

int M1_1A = 2; // front left motor fowards
int M1_2A = 3; // front left motor reverse
int M2_1A = 5; // front right motor forwards
int M2_2A = 6; // front right motor reverse
int M3_1A = 7;  // back left motor forwards
int M3_2A = 8;  // back left motor reverse
int M4_1A = 9;  // back right motor forwards
int M4_2A = 10;  // back right motor reverse

const int trig_pin = 22; // trig connected to pin 22
const int echo_pin = 23; // echo connected to pin 23
long duration;
float duration_f;
float distance_cm_ultrasound;

int PWM = 90;
int init_delay = 0;

SharpIR IR_right_sensor = SharpIR(IR_right, model);
SharpIR IR_left_sensor = SharpIR(IR_left, model);

int right_sensor_LED = 52;
int left_sensor_LED = 52;

void setup() 
{
  myservo.attach(servo_pin); // attaching servo to pin

  pinMode(M1_1A, OUTPUT); // configuring the motor pins as outputs
  pinMode(M1_2A, OUTPUT);
  pinMode(M2_1A, OUTPUT);  
  pinMode(M2_2A, OUTPUT);
  pinMode(M3_1A, OUTPUT);  
  pinMode(M3_2A, OUTPUT);
  pinMode(M4_1A, OUTPUT);  
  pinMode(M4_2A, OUTPUT);

  pinMode(right_sensor_LED, OUTPUT);  
  pinMode(left_sensor_LED, OUTPUT);

  pinMode(trig_pin, OUTPUT); // configuring the ultrasound pins
  pinMode(echo_pin, INPUT);

  Serial.begin(9600); // configure Serial I/O ports for 9600 bits per second
}

void loop() 
{
  // 10 second delay before robot begins moving
  if (init_delay < 1)
  {
    delay(10000);
    init_delay = 1;
  }

  // straighten servo
  myservo.write(90);

  // read distance of obstacle in front of the robot using ultrasound sensor
  read_distance_ultrasound();
   
  // read analog value of IR sensors
  int ir_right_analog = analogRead(A3);
  int ir_left_analog = analogRead(A4);
  
  // calculate voltage from analog value of IR sensors
  float ir_right_v = ir_right_analog * (5.0 / 1023);
  float ir_left_v = ir_left_analog * (5.0 / 1023);

  // read distance of obstacles from the sides of the robot using IR sensors
  int distance_right_cm = IR_right_sensor.distance();
  int distance_left_cm = IR_left_sensor.distance();

  // compare the distances
  compareDistances(distance_right_cm, distance_left_cm);

  delay(50);
}

void compareDistances(int right_sensor_cm, int left_sensor_cm)
{
  // robot is about 17 cm wide
  // the maze was about 60 cm wide

  // checking to see if the robot is in the middle of the walls. if its in the middle, the robot will go forwards
  if (right_sensor_cm >= 21 && right_sensor_cm <= 24 && left_sensor_cm >= 21 && left_sensor_cm <= 24)
  {
    update_motors(PWM, PWM, PWM, PWM);
  }

  // if the robot is too close to the left wall, the robot will shift right
  else if (right_sensor_cm > 25 && left_sensor_cm < 20)
  {
    update_motors(PWM * 1.5, PWM, PWM, PWM * 1.5);
    digitalWrite(left_sensor_LED, HIGH);
  }
  
  // if the robot is too close to the right wall, the robot will shift left
  else if (left_sensor_cm > 25 && right_sensor_cm < 20)
  {
    update_motors(PWM, PWM * 1.5, PWM * 1.5, PWM);
    digitalWrite(right_sensor_LED, HIGH);
  }

  // default to going forwards
  else
  {
    update_motors(PWM, PWM, PWM, PWM);
  }
}

// shutdown function
// the shutdown function stops the robot completely
// the robot will continue if the Arduino reset button is pressed

void shutdown()
{
  analogWrite(M1_1A, LOW);
  analogWrite(M2_1A, LOW);
  analogWrite(M3_1A, LOW);
  analogWrite(M4_1A, LOW);

  analogWrite(M1_2A, LOW);
  analogWrite(M2_2A, LOW);
  analogWrite(M3_2A, LOW);
  analogWrite(M4_2A, LOW);

  myservo.write(90);

  while(1);
}

// motor functions

void update_motors(int PWM_M1, int PWM_M2, int PWM_M3, int PWM_M4)
{
  analogWrite(M1_1A, PWM_M1);
  analogWrite(M2_1A, PWM_M2);
  analogWrite(M3_1A, PWM_M3);
  analogWrite(M4_1A, PWM_M4);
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

void move_left(int PWM, int time)
{
  analogWrite(M1_2A, PWM);
  analogWrite(M2_1A, PWM);
  analogWrite(M3_1A, PWM);
  analogWrite(M4_2A, PWM);

  delay(time);
}

void move_right(int PWM, int time)
{
  analogWrite(M1_1A, PWM);
  analogWrite(M2_2A, PWM);
  analogWrite(M3_2A, PWM);
  analogWrite(M4_1A, PWM);

  delay(time);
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

// ultrasound sensor functions

float read_distance_ultrasound()
{
  digitalWrite(trig_pin, LOW);
  delayMicroseconds(2);
  digitalWrite(trig_pin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig_pin, LOW);
  duration = pulseIn(echo_pin, HIGH);

  duration_f = duration * 1.0;
  distance_cm_ultrasound = duration * 0.0343 / 2.0;

  // if the ultrasoud distance is less than or equal to 15 cm, check the IR sensors
  if (distance_cm_ultrasound <= 15)
  {
    stop(1);
    int distance_right_cm = IR_right_sensor.distance();
    Serial.print(distance_right_cm); Serial.print("  ");
    int distance_left_cm = IR_left_sensor.distance();
    Serial.println(distance_left_cm);

    // if there is an opening on the right side of the robot, rotate the robot 90 degrees to the right
    if (distance_right_cm > 35 ) 
    {
      move_right(110, 400);
      stop(1);
      delay(100);
      rotate_right(110, 540);
      stop(1);
    }

    // if there is an opening on the left side of the robot, rotate the robot 90 degrees to the left
    else if (distance_left_cm > 35) 
    {
      move_left(110, 400);
      stop(1);
      delay(100);
      rotate_left(110, 500);
      stop(1);
    }

    // if there are no openings, the robot has reached the end of the maze. robot shuts down
    else
    {
      for (int i = 0; i <= 2; i++)
      {
        myservo.write(50);
        delay(250);
        myservo.write(110);
        delay(250);
      }

      shutdown();
    }
  }

  return;
}