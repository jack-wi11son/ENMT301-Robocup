/************************************
 *        finite_state_machine.cpp       *
 *************************************/

 /* This is for functions and tasks for
  *  state logic */

#include "finite_state_machine.h"
#include "sensors.h"
#include "motors.h"
#include "smartmove.h"

enum states {
  START,
  HOME,
  SEARCHING,
  WEIGHTCOLLECTED,
  RETURNHOME,
};

#define RUN_TIME 1000*15

enum states g_CurrentState = START;

int g_moved = 0;

void runStateMachine(void) 
{
  // if (millis() > RUN_TIME) {
  //   g_CurrentState = RETURNHOME;
  // }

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
      // MoveForwardAvoid(10);
      // // Serial.println(GetOdom());
      // if (GetOdom() > 1000) {
      //   g_CurrentState = RETURNHOME;
      // }

      MoveTo(0,2000,10);
      
      break;
    case WEIGHTCOLLECTED:
      // printf("High level");
      break;
    case RETURNHOME:
      // printf("High level");
      if (!g_moved){
        g_moved = MoveTo(0,0,10);
      }
      break;
  }
}