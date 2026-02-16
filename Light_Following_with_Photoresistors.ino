// ELE8941 W24
// Lab 5
// Vincent Haley

// FUTURE IMPROVEMENTS: 
// 1. If robot is close to the light source, stop the robot until the light moves away
// 2. Robot turning angle dependant on the difference between the two photocells
// 3. Ambient light calibration during startup
// 4. Flashlight calibration during startup. Once finished, the robot will begin to follow the flashlight

int M1_1A = 2; // front left motor forwards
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

  Serial.begin(9600); // configure Serial I/O ports for 9600 bits per second
}

void loop()
{
  // read analog integer value of the photocell circuits
  int lightSensorR = analogRead(A1); 
  int lightSensorL = analogRead(A2);

  // calculate the bias resistor (4.7k ohms) voltages
  float LDR_volt_R = lightSensorR * (5.0 / 1023); 
  float LDR_volt_L = lightSensorL * (5.0 / 1023); 

  // calculate the photocell resistances
  float calc_res_r = ((5.0 - LDR_volt_R) / (LDR_volt_R / 4700.0)) / 1000.0;
  float calc_res_l = ((5.0 - LDR_volt_L) / (LDR_volt_L / 4700.0)) / 1000.0;

  // print results in serial monitor (utilized for testing and troubleshooting)
  Serial.print("A1_Int "); Serial.print(lightSensorR);
  Serial.print(" LDR_volt_R = "); Serial.print(LDR_volt_R);
  Serial.print("  Res R = "); Serial.print(calc_res_r);
  Serial.print("   A2_Int "); Serial.print(lightSensorL);
  Serial.print(" LDR_volt_L = "); Serial.print(LDR_volt_L);
  Serial.print("  Res L = "); Serial.println(calc_res_l);

  // call function that compares the analog integer value between the two circuits
  compareLightSensors(lightSensorR, lightSensorL);
}

void compareLightSensors(float rightSensor, float leftSensor)
{
  int PWM = 90; // set PWM value

  if (rightSensor < 200 && leftSensor < 200) // if both of the sensors are in darkness, stop the robot
  {
    stop();
  }

  if (rightSensor > leftSensor + 100) // if the right sensor is exposed to more light than the left, veer/turn the robot right
  {
    update_motors(150, PWM);
  }

  else if (leftSensor > rightSensor + 100) // if the left sensor is exposed to more light than the left, veer/turn the robot left
  {
    update_motors(PWM, 150);
  }

  else
  {
    update_motors(PWM), PWM); // if the light sensors are relatively equal, robot continues forwards
  }
}

// motor functions

void update_motors(int PWM_left, int PWM_right)
{
  analogWrite(M1_1A, PWM_left);
  analogWrite(M2_1A, PWM_right);
  analogWrite(M3_1A, PWM_left);
  analogWrite(M4_1A, PWM_right);
}

void stop()
{
  digitalWrite(M1_1A, LOW);
  digitalWrite(M2_1A, LOW);
  digitalWrite(M3_1A, LOW);
  digitalWrite(M4_1A, LOW);

  digitalWrite(M1_2A, LOW);
  digitalWrite(M2_2A, LOW);
  digitalWrite(M3_2A, LOW);
  digitalWrite(M4_2A, LOW);

  while(1);
}