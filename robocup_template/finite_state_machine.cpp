#include <cmath>
/************************************
 *        finite_state_machine.h       *
 *************************************/

 /* This is for functions and tasks for
  *  deciding which state the robot is in  */


#include "Arduino.h"
#include "finite_state_machine.h"
#include "sensors.h"
#include "motors.h"
#include "return_to_base.h"

#include <stdint.h>
#include <math.h>

enum states {
  START,
  HOME,
  SEARCHING,
  WEIGHTCOLLECTED,
  RETURNHOME,
};

enum states g_CurrentState = START;



void runStateMachine(void) 
{
  switch (g_CurrentState) {
    case START:
      // Serial.println("Start State \n");
      if (1) {
        g_CurrentState = SEARCHING;
      }
      break;
    case HOME:
      // printf("Medium level");
      MoveForward(0);
      break;
    case SEARCHING:
      // printf("High level");
      MoveForwardAvoid();
      // Serial.println(GetOdom());
      if (GetOdom() > 1000) {
        g_CurrentState = RETURNHOME;
      }
      break;
    case WEIGHTCOLLECTED:
      // printf("High level");
      break;
    case RETURNHOME:
      // printf("High level");
      if (GetDisHome() < 50) {
       g_CurrentState = HOME;
      }
      return_to_base();
      break;
  }
}

/*
*Moves forward at full speed and avoids obstacles. moves into free space 
*/
void MoveForwardAvoid(void)
{
  if ((TofcentreValue() < 500) | (TofleftValue() < 100) | (TofrightValue() < 100)) {
    if (TofleftValue() > TofrightValue()) {
      MoveRight(10);
    } else {
      MoveLeft(10);
    }
  } else {
    MoveForward(10);
  }
}





