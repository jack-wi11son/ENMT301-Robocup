/************************************
 *        finite_state_machine.h       *
 *************************************/

 /* This is for functions and tasks for
  *  deciding which state the robot is in  */


#include "Arduino.h"
#include "finite_state_machine.h"
#include "sensors.h"
#include "motors.h"

#include <stdint.h>

enum states {
  START,
  HOME,
  SEARCHING,
  WEIGHTCOLLECTED
};

enum states g_CurrentState = START;

void runStateMachine(void) 
{
  switch (g_CurrentState) {
    case START:
      Serial.println("Start State \n");
      MoveForward(5);
      break;
    case HOME:
      // printf("Medium level");
      break;
    case SEARCHING:
      // printf("High level");
      break;
    case WEIGHTCOLLECTED:
      // printf("High level");
      break;
  }
}


