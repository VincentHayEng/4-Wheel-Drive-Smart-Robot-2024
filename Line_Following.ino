// ELE8941 W24
// Line Following
// Vincent Haley

int M1_1A = 2; // front left motor fowards
int M1_2A = 3; // front left motor reverse
int M2_1A = 5; // front right motor forwards
int M2_2A = 6; // front right motor reverse
int M3_1A = 7;  // back left motor forwards
int M3_2A = 8;  // back left motor reverse
int M4_1A = 9;  // back right motor forwards
int M4_2A = 10;  // back right motor reverse

int PWM = 65;
int init_delay = 0;

int ls_D1 = 45;
int ls_D2 = 47;
int ls_D3 = 49;
int ls_D4 = 51;
int ls_D5 = 53;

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

  pinMode(ls_D1, INPUT);
  pinMode(ls_D2, INPUT);
  pinMode(ls_D3, INPUT);
  pinMode(ls_D4, INPUT);
  pinMode(ls_D5, INPUT);


  Serial.begin(9600); // configure Serial I/O ports for 9600 bits per second
}

void loop() 
{
  // 5 second delay before robot begins moving
  if (init_delay < 1)
  {
    delay(5000);
    init_delay = 1;
  }

  int dr_ls_D1 = digitalRead(ls_D1);
  int dr_ls_D2 = digitalRead(ls_D2);
  int dr_ls_D3 = digitalRead(ls_D3);
  int dr_ls_D4 = digitalRead(ls_D4);
  int dr_ls_D5 = digitalRead(ls_D5);

  checkLineSensor(dr_ls_D1, dr_ls_D2, dr_ls_D3, dr_ls_D4, dr_ls_D5);
}

void checkLineSensor(int dr_ls_D1, int dr_ls_D2, int dr_ls_D3, int dr_ls_D4, int dr_ls_D5)
{
  if (dr_ls_D1 && !dr_ls_D3)
  {
    update_motors(0, PWM, 0, PWM);
    Serial.println(" D1 not D3");
  }

  else if (dr_ls_D5 && !dr_ls_D3)
  {
    update_motors(PWM , 0, PWM, 0);
    Serial.println(" D5 not D3");
  }

  else if (dr_ls_D2 && !dr_ls_D3)
  {
    update_motors(PWM - 10, PWM, PWM - 10, PWM);
    Serial.println(" D2 not D3");

  }

  else if (dr_ls_D4 && !dr_ls_D3)
  {
    update_motors(PWM, PWM - 10, PWM, PWM - 10);
    Serial.println(" D4 not D3");

  }

  else if (!dr_ls_D1 && !dr_ls_D2 && !dr_ls_D3 && !dr_ls_D4 && !dr_ls_D5)
  {
    stop(500);
    Serial.println("Shutdown");

  }

  else
  {
    update_motors(PWM, PWM, PWM, PWM);
    Serial.println("Forward");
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

