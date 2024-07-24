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

//postion globals in mm

uint32_t g_XPos = 0;
uint32_t g_YPos = 0;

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
      break;
    case SEARCHING:
      // printf("High level");
      MoveForwardAvoid();
      break;
    case WEIGHTCOLLECTED:
      // printf("High level");
      break;
  }
}

/*
*Moves forward at full speed and avoids obstacles. moves into free space 
*/
void MoveForwardAvoid(void)
{
  if (TofcentreValue() < 500 | TofleftValue() < 100 | TofrightValue() < 100) {
    if (TofleftValue() > TofrightValue()) {
      MoveLeft(10);
    } else {
      MoveRight(10);
    }
  } else {
    MoveForward(10);
  }
}

void CalcPos(void)
{
  g_XPos += 
}


