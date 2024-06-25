#include "motors.h"
#include "Arduino.h"
#include <Servo.h>


/* Check whether the speed value to be written is within the maximum
 *  and minimum speed caps. Act accordingly.
 *
 */
uint16_t check_speed_limits(uint16_t speed) {
  Serial.println("Check the motor speed limit \n");
  if speed > MAX_SPEED_CAP {
    speed = MAX_SPEED_CAP;
  } else if speed < MIN_SPEED_CAP {
    speed = MIN_SPEED_CAP;
  }
  return speed;
}


/* In this section, the motor speeds should be updated/written.
 *It is also a good idea to check whether value to write is valid.
 *It is also a good idea to do so atomically!
 */
void set_motor(Servo motor, uint16_t speed) {

  Serial.println("Change the motor speed \n");
  
  speed = check_speed_limits(speed);

  motor.writeMicroseconds(speed);

}



