/* Echegoyen-Joshua-MP03.ino
 * This program uses a joystick connected to an ESP32 to control both a servo motor and a DC motor. 
 The x-axis controls the servo position from -75 degrees to 75 degrees, while the y-axis controls the DC motor speed from 0% to 90%. 
 The button state, servo angle, motor speed, and joystick values are displayed on the Serial monitor.
 * Author: Joshua Echegoyen
 * Last revised: 9/29/2026
 *
 */

const int servoPin = 25;  // pin 25 is the Servo control signal
const int servoBits = 16;
const int motorBits = 16;
int maxServoCount = (pow(2, servoBits) - 1);  // 2^N – 1 = 65535 for 16 bits
int maxMotorCount = (pow(2, motorBits) - 1);
const int servoFreq = 50;  // this servo requires 50Hz PWM
const int motorFreq = 500;
const int zeroAnglePW = 500;  // pulse width in microsec for zero angle
const int maxAnglePW = 2500;  // pulse width in microsec for 180 angle
int angle;
int motorSpeed;
int servoAngle;


int minPulseCount = (0.000001 * zeroAnglePW) * servoFreq * maxServoCount;  //convert to sec
int maxPulseCount = (0.000001 * maxAnglePW) * servoFreq * maxServoCount;   //convert to sec
int servoPulseCount;

const int motorPin = 27;  // PWM output pin to control the DC motor
int motorPulseCount;


const int xPin = 34;         // The x-axis potentiometer analog input
const int yPin = 35;         // The y-axis potentiometer analog input
const int buttonPin = 33;    // The joystick pushbutton input
int xAxisValue, yAxisValue;  // Declare the variables that store joystick position
int buttonValue;             // Variable for the button state

void setup() {
  Serial.begin(57600);  // Starting the Serial Monitor, helpful to wait for setup to complete
  delay(500);
  // use the internal pullup resistor for the joystick button (SW)
  // initialize the button as high (1), then when pressed
  // it pulls the pin to GND (0)
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(motorPin, OUTPUT);
  pinMode(servoPin, OUTPUT);

  ledcAttach(servoPin, servoFreq, servoBits);  // attach the Servo
  ledcAttach(26, motorFreq, motorBits);        // dummy attach
  ledcAttach(motorPin, motorFreq, motorBits);  // attach the Motor
}


void loop() {
  xAxisValue = analogRead(xPin);  // Get values for x- and y- axes
  yAxisValue = analogRead(yPin);
  buttonValue = digitalRead(buttonPin);


// Displays the values of the joystick, servo angle, motor speed, and button state in the Serial Monitor
  setServoAngle(xAxisValue);
  setMotorSpeed(yAxisValue);
  Serial.print("X: ");
  Serial.print(xAxisValue);

  Serial.print(" | Y: ");
  Serial.print(yAxisValue);

  Serial.print(" | Button: ");
  Serial.print(buttonValue);

  Serial.print(" | Servo: ");
  Serial.print(angle);

  Serial.print(" deg | Motor: ");
  Serial.print(motorSpeed);

  Serial.println("%");

  delay(300);  // slow down screen printing
}

// Uses the x-axis of the joystick to control the rotation angle of the servo motor
void setServoAngle(int xAxisValue) {
  angle = map(xAxisValue, 0, 4095, -75, 75);   // Converts the joystick value to an angle between -75 degrees and 75 degrees
  angle = constrain(angle, -75, 75);

  if (angle <= 4 && angle >= -4) {  // If the value of angle is between -4 and 4, then the servo angle displayed will be 0
    angle = 0;
  }
  servoAngle = map(xAxisValue, 0, 4095, 0, 180);    // Converts the joystick position to the value of an angle between 0 and 180 degrees
  servoAngle = constrain(servoAngle, 0, 180);
  servoPulseCount = map(servoAngle, 0, 180, minPulseCount, maxPulseCount);   // Calculates the PWM pulse count required to rotate the servo



  ledcWrite(servoPin, servoPulseCount);   // Sends the PWM signal to the servo motor
  delay(50);
}


// Uses the y-axis of the joystick to control the DC motor's speed
void setMotorSpeed(int yAxisValue) {
  if (yAxisValue <= 1940) {      // Keeps the motor off when the joystick's values are at or below its base value
    motorSpeed = 0;
    motorPulseCount = 0;
  } else {
    motorSpeed = map(yAxisValue, 1940, 4095, 0, 90);      // Changes the joystick's value to the speed of the motor from 0% to 90% speed
    motorSpeed = constrain(motorSpeed, 0, 90);
    motorPulseCount = map(motorSpeed, 0, 90, 0, maxMotorCount);    // Converts motor speed percentage into a PWM value for the motor
  }

  ledcWrite(motorPin, motorPulseCount);  // Send the PWM signal to the DC motor
  delay(50);
}
