#include "Arduino.h"
#include "motors.h"

static uint16_t g_rightMotorSpeed = 1500; //above 1500 forwards
static uint16_t g_leftMotorSpeed = 1500; //below 1500 forwards

Servo leftMotor, rightMotor;

void motor_init(void) {
  leftMotor.attach(LEFT_MOTOR_ADDRESS);
  rightMotor.attach(RIGHT_MOTOR_ADDRESS);
}

/* Check whether the speed value to be written is within the maximum
 *  and minimum speed caps. Act accordingly.
 *
 */
uint16_t check_speed_limits(uint16_t speed) {
  Serial.println("Check the motor speed limit \n");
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
  Serial.println("Change the motor speed \n");

  g_leftMotorSpeed = check_speed_limits(g_leftMotorSpeed);
  g_rightMotorSpeed = check_speed_limits(g_rightMotorSpeed);

  leftMotor.writeMicroseconds(g_leftMotorSpeed);
  rightMotor.writeMicroseconds(g_rightMotorSpeed);
}


/*Moves the robot forwards  
* takes values 1 - 10 to determine how fast forward
*/
void MoveForward(uint8_t speed) {
  g_rightMotorSpeed = 1500 + (450 * speed)/ 10;
  g_leftMotorSpeed = 1500 - (450 * speed)/ 10;
}



