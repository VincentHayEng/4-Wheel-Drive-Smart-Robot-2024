// ELE8941 W24
// Lab 6
// Vincent Haley

// FUTURE IMPROVEMENTS:
// 1. utilize ultrasound sensor like a radar
// 2. less assumption and risk with the movements
// 3. figure out way to have constant movement while avoiding obstacles

#include <string.h>
#include <Servo.h>
Servo myservo;

int servo_pin = 11; // servo will use pin 11

int M1_1A = 2; // front left motor fowards
int M1_2A = 3; // front left motor reverse
int M2_1A = 5; // front right motor forwards
int M2_2A = 6; // front right motor reverse
int M3_1A = 7;  // back left motor forwards
int M3_2A = 8;  // back left motor reverse
int M4_1A = 9;  // back right motor forwards
int M4_2A = 10;  // back right motor reverse

long duration;
float duration_f;
float distance_cm; 
int dist_arr[7] = {0,0,0,0,0,0,0};
int arr_pos; 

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

  pinMode(trig_pin, OUTPUT); // configuring the ultrasound pins
  pinMode(echo_pin, INPUT);

  Serial.begin(9600);  // configure Serial I/O ports for 9600 bits per second
}

void loop() 
{
  // set all elements in the array to a value of 0
  int n = sizeof(dist_arr) / sizeof(dist_arr[0]);
  memset(dist_arr, 0, n * sizeof(dist_arr[0]));
  
  // set the array index to 1. index 0 and 6 will be used for 0 degrees and 180 degrees
  arr_pos = 1;
 
  // read distances within degrees 30 to 150 at increments of 30
  // every time the function is called, the value of arr_pos increments by 1
  // if an object is within 30 centimeters of the robot, the element of the index is set to a 1
  turn_servo_read_distance(30, 500, arr_pos);
  turn_servo_read_distance(60, 500, arr_pos);
  turn_servo_read_distance(90, 500, arr_pos);
  turn_servo_read_distance(120, 500, arr_pos);
  turn_servo_read_distance(150, 500, arr_pos);
  myservo.write(90);

  // determine the direction the robot can/must go and move
  determine_direction_and_move();
}

void turn_servo_read_distance(int servo_write, int time, int i)
{
  myservo.write(servo_write); // turn servo at specified angle
  read_distance(i); // read distance
  delay(time);
  arr_pos++; // increment arr_pos by 1
}

void determine_direction_and_move()
{
  // if angles 60 through 120 have no obstacles, move forwards
  if (dist_arr[2] == 0 && dist_arr[3] == 0 && dist_arr[4] == 0)
  {
    forward(110, 750);
    stop(1);
  }

  // if there is an obstacle in front, default to moving left
  else if (dist_arr[2] == 0 && dist_arr[3] == 1 && dist_arr[4] == 0)
  {
    move_left(120, 400);
    stop(1);
  }

  // if there is an obstacle at 60 degrees, move left then forwards
  else if (dist_arr[2] == 1 && dist_arr[3] == 0 && dist_arr[4] == 0) 
  {
    move_left(120, 400);
    stop(1);
    forward(110, 750);
    stop(1);
  }

  // if there is an obstacle at 120 degrees, move right then forwards
  else if (dist_arr[2] == 0 && dist_arr[3] == 0 && dist_arr[4] == 1) 
  {
    move_right(120, 400);
    stop(1);
    forward(110, 750);
    stop(1);
  }

  // check if there is an obstacle at both 60 and 120 degrees
  else if (dist_arr[2] == 1 && dist_arr[4] == 1) 
  {
    
    // if there is an opening at 30 degrees, move right then forwards
    if (dist_arr[1] == 0)
    {
      move_right(120, 750);
      stop(1);
      forward(110, 750);
      stop(1);
    } 
    
    // if there is an opening at 150 degrees, move left then forwards
    else if (dist_arr[5] == 0)
    {
      move_left(120, 750);
      stop(1);
      forward(110, 750);  
      stop(1); 
    }
    
    // backtrack if conditions above are not met
    else
    {
      backtrack();
    }
  }

  // backtrack if conditions above are not met
  else
  {
    backtrack();
  }
}

void backtrack()
{
  // set all elements in the array to a value of 0
  int n = sizeof(dist_arr) / sizeof(dist_arr[0]);
  memset(dist_arr, 0, n * sizeof(dist_arr[0]));  

  // reverse the robot, then check for obstacles to the right (0 degrees) and to the left (180 degrees)
  reverse(90, 750);
  stop(1);
  turn_servo_read_distance(0, 500, 0);
  turn_servo_read_distance(180, 500, 6);

  // if there is an obstacle on the right side, rotate left and move forwards
  if (dist_arr[0] == 1 && dist_arr[6] == 0)
  {
    rotate_left(110, 500);
    stop(1);
    forward(110, 750);
    stop(1);
  }

  // if there are no obstacles on either side, default to rotating right
  else if (dist_arr[0] == 0 && dist_arr[6] == 0)
  {
    rotate_right(110, 500);
    stop(1);
  }

  // if there is an obstacle on the left side, rotate right and move forwards
  else if (dist_arr[0] == 0 && dist_arr[6] == 1)
  {
    rotate_right(110, 500);
    stop(1);
    forward(110, 750);
    stop(1);
  }

  else
  {
    backtrack();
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

// ultrasound sensor functions

float read_distance(int obj_t_or_f)
{
  digitalWrite(trig_pin, LOW);
  delayMicroseconds(2);
  digitalWrite(trig_pin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig_pin, LOW);
  duration = pulseIn(echo_pin, HIGH);

  duration_f = duration * 1.0;
  distance_cm = duration * 0.0343 / 2.0;

  // if the distance is less than or equal to 30 cm, set the array element to a 1
  if (distance_cm <= 30)
  {
    dist_arr[obj_t_or_f] = 1;
  }

  return;
}
