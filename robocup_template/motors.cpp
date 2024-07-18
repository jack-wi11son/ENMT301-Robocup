#include "Arduino.h"
#include "motors.h"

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
  
  //speed = check_speed_limits(speed);

  leftMotor.writeMicroseconds(1750);
  rightMotor.writeMicroseconds(1250);
}


/*Moves the robot forwards  
* takes values 1 - 10 to determine how fast forward
*/
void MoveForward(uint8_t speed) {
  // set_motor(leftMotor, 1500 + (450*speed/10));
  // set_motor(rightMotor, 1500 - (450*speed/10));
}



