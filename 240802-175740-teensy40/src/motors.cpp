#include <stdint.h>
#include "Arduino.h"
#include "motors.h"
#include "sensors.h"
#include <stdint.h>

//motor speed globals
static uint16_t g_rightMotorSpeed = 1500; //above 1500 forwards
static uint16_t g_leftMotorSpeed = 1500; //below 1500 forwards
static uint16_t g_combineMotorSpeedleft = 1500;
static uint16_t g_combineMotorSpeedright = 1500;

//globals for dc motor encoder
volatile int encoderPos1 = 0;
int lastReportedPos1 = 1;

volatile int encoderPos2 = 0;
int lastReportedPos2 = 1;

boolean A_set1 = false;
boolean B_set1 = false;
boolean A_set2 = false;
boolean B_set2 = false;

//globals for odometry in mm
#define ENCODER_TO_1000MM 85
static float g_odom = 0;
static float prevEncoder1;
static float prevEncoder2;
enum PinAssignments {
  encoder1PinA = 2,
  encoder1PinB = 3,
  encoder2PinA = 4,
  encoder2PinB = 5,
};

// Servo gate assignments
#define BACKGATE_PIN 7
#define FRONTGATE_PIN 8

#define FRONT_CENTRE 1700
#define FRONT_CLOSE 800
#define FRONT_OPEN 2500
#define FRONT_HALF_OPEN 2100
#define FRONT_HALF_CLOSE 1350

#define BACKOPEN 2250
#define BACKCLOSED 1750

typedef enum {
  CENTRE,
  LEFT,
  RIGHT,
  OPEN,
  CLOSED,
} GatePos;

GatePos g_FrontGatePOS = CENTRE;
GatePos g_BackGatePOS = CLOSED;

Servo leftMotor, rightMotor, leftCombineMotor, rightCombineMotor, frontGate, backGate;

void motor_init(void) {
  leftMotor.attach(LEFT_MOTOR_ADDRESS);
  rightMotor.attach(RIGHT_MOTOR_ADDRESS);
  leftCombineMotor.attach(LEFT_COMBINE_MOTOR_ADDRESS);
  rightCombineMotor.attach(RIGHT_COMBINE_MOTOR_ADDRESS);
  frontGate.attach(FRONTGATE_PIN);
  backGate.attach(BACKGATE_PIN);

  frontGateCentre();
  BackGateClose();
}

/* Check whether the speed value to be written is within the maximum
 *  and minimum speed caps. Act accordingly.
 *
 */
uint16_t check_speed_limits(uint16_t speed) {
  // Serial.println("Check the motor speed limit \n");
  if (speed > MAX_SPEED_CAP ){
    speed = MAX_SPEED_CAP;
  } else if (speed < MIN_SPEED_CAP) {
    speed = MIN_SPEED_CAP;
  }
  return speed;
}

/* In this section, the motor speeds should be updated/written.
 *It is also a good idea to check whether value to write is valid.
 *It is also a good idea to do so atomically!
 */
void set_motor(void) {
  //Serial.println(g_leftMotorSpeed);
  //Serial.println(g_rightMotorSpeed);

  g_leftMotorSpeed = check_speed_limits(g_leftMotorSpeed);
  g_rightMotorSpeed = check_speed_limits(g_rightMotorSpeed);
  g_combineMotorSpeedleft = check_speed_limits(g_combineMotorSpeedleft);
  g_combineMotorSpeedright = check_speed_limits(g_combineMotorSpeedright);

  leftMotor.writeMicroseconds(g_leftMotorSpeed);
  rightMotor.writeMicroseconds(g_rightMotorSpeed);
  leftCombineMotor.writeMicroseconds(g_combineMotorSpeedleft);
  rightCombineMotor.writeMicroseconds(g_combineMotorSpeedright);

}


/*Moves the robot forwards  
* takes values 1 - 10 to determine how fast forward
*/
void MoveForward(uint8_t speed) 
{
  g_rightMotorSpeed = 1500 - ((450 * speed)/ 10);
  g_leftMotorSpeed = 1500 + ((450 * speed)/ 10) - 30;  // Balance drift
}

void MoveBackward(uint8_t speed)
{
  g_rightMotorSpeed = 1500 + (450 * speed)/ 10;
  g_leftMotorSpeed = 1500 - (450 * speed)/ 10;
}

/**/
void TurnLeft(uint8_t speed)
{
  g_rightMotorSpeed = 1500 - (450 * speed)/ 10;
  g_leftMotorSpeed = 1500 - (450 * speed)/ 10;
}

void TurnRight(uint8_t speed)
{
  g_rightMotorSpeed = 1500 + (450 * speed)/ 10;
  g_leftMotorSpeed = 1500 + (450 * speed)/ 10;
}

void TurnLeftForTime(uint8_t speed, unsigned long duration)
{
  TurnLeft(speed);
  set_motor();
  delay(duration);
  
  g_rightMotorSpeed = 1500;  
  g_leftMotorSpeed = 1500;  
}

void TurnRightForTime(uint8_t speed, unsigned long duration)
{
  TurnRight(speed);
  set_motor();
  delay(duration);
  
  g_rightMotorSpeed = 1500;  
  g_leftMotorSpeed = 1500;  
}

void SetHeadingDeg(float target_heading) {
    // Normalize the target heading to be within [0, 360) range
    target_heading = fmod(target_heading, 360.0);
    if (target_heading < 0) {
        target_heading += 360.0;
    }

    float target_heading_high = fmod(target_heading + 5.0, 360.0);
    float target_heading_low = fmod(target_heading - 5.0 + 360.0, 360.0);

    while (!((GetHeadingDeg() > target_heading_low && GetHeadingDeg() < target_heading_high) ||
             (target_heading_high < target_heading_low && 
              (GetHeadingDeg() > target_heading_low || GetHeadingDeg() < target_heading_high)))) {
        TurnLeft(8);
    }
}

void RunCombineMotors(uint8_t speed) {
  g_combineMotorSpeedleft = 1500 - (450 * speed)/ 10;
  g_combineMotorSpeedright = 1500 + (450 * speed)/ 10;
}

void encoderSetUp(void)
{
  pinMode(encoder1PinA, INPUT);       //Set encoder pins as inputs
  pinMode(encoder1PinB, INPUT); 
  pinMode(encoder2PinA, INPUT); 
  pinMode(encoder2PinB, INPUT); 

  attachInterrupt(digitalPinToInterrupt(2), doEncoder1A, CHANGE);  //Set up an interrupt for each encoder
  attachInterrupt(digitalPinToInterrupt(4), doEncoder2A, CHANGE);
}

void printEncoderSerial(void)
{
  if ((lastReportedPos1 != encoderPos1)||(lastReportedPos2 != encoderPos2)) 
  {
    Serial.print("Index:");
    Serial.print(encoderPos1, DEC);
    Serial.print(":");
    Serial.print(encoderPos2, DEC);
    Serial.println();
    lastReportedPos1 = encoderPos1;
    lastReportedPos2 = encoderPos2;
  }
}

// Interrupt on A changing state
void doEncoder1A(void)
{
  // Test transition
  A_set1 = digitalRead(encoder1PinA) == HIGH;
  // and adjust counter + if A leads B
  encoderPos1 += (A_set1 != B_set1) ? -1 : +1;
  
  B_set1 = digitalRead(encoder1PinB) == HIGH;
  // and adjust counter + if B follows A
  encoderPos1 += (A_set1 == B_set1) ? -1 : +1;
}


// Interrupt on A changing state
void doEncoder2A(void)
{
  // Test transition
  A_set2 = digitalRead(encoder2PinA) == HIGH;
  // and adjust counter + if A leads B
  encoderPos2 += (A_set2 != B_set2) ? +1 : -1;
  
   B_set2 = digitalRead(encoder2PinB) == HIGH;
  // and adjust counter + if B follows A
  encoderPos2 += (A_set2 == B_set2) ? +1 : -1;
}

void OdomReading(void)
{
  float localencoder1 = encoderPos1;
  float localencoder2 = encoderPos2;
  float deltaEncoder = ((localencoder1 - prevEncoder1) + (localencoder2 - prevEncoder2)) / 2;
  g_odom += ENCODER_TO_1000MM * deltaEncoder / 1000; // convert from encoder value to 1000*mm then to mm
  prevEncoder1 = localencoder1;
  prevEncoder2 = localencoder2;
}

float GetOdom(void)
{
  return g_odom;
}

int getFrontGatePOS(void)
{
  return g_FrontGatePOS;
}

void frontGateCentre(void)
{
  frontGate.writeMicroseconds(FRONT_CENTRE);
  //delay(30);
  g_FrontGatePOS = CENTRE;
}

void frontGateClose(void)
{
  frontGate.writeMicroseconds(FRONT_CLOSE);
  //delay(30);
  g_FrontGatePOS = LEFT;
}

void frontGateOpen(void)
{
  frontGate.writeMicroseconds(FRONT_OPEN);
  //delay(30);
  g_FrontGatePOS = RIGHT;
}

void frontGateHalfOpen(void)
{
  frontGate.writeMicroseconds(FRONT_HALF_OPEN);
  //delay(30);
  g_FrontGatePOS = RIGHT;
}

void frontGateHalfClose(void)
{
  frontGate.writeMicroseconds(FRONT_HALF_CLOSE);
  //delay(30);
  g_FrontGatePOS = RIGHT;
}

int getBackGatePOS(void)
{
  return g_BackGatePOS;
}

void BackGateOpen(void)
{
  backGate.writeMicroseconds(BACKOPEN);
  //delay(30);
  g_BackGatePOS = OPEN;
}

void BackGateClose(void)
{
  backGate.writeMicroseconds(BACKCLOSED);
  //delay(30);
  g_BackGatePOS = CLOSED;
}





