/************************************
 *        finite_state_machine.cpp       *
 *************************************/

 /* This is for functions and tasks for
  *  state logic */

#include "finite_state_machine.h"
#include "weight_collection.h"
#include "sensors.h"
#include "motors.h"
#include "smartmove.h"
#include "Arduino.h"

enum states {
  START,
  HOME,
  SEARCHING,
  WEIGHTCOLLECTION,
  RETURNHOME,
};

#define RUN_TIME 1000*60

enum states g_CurrentState = START;

int g_moved = 0;

void runStateMachine(void) 
{
//   if (millis() > RUN_TIME) {
//     g_CurrentState = RETURNHOME;
//   }
  //Serial.println(g_CurrentState);
  switch (g_CurrentState) {
    case START:
      // Serial.println("Start State \n");
      frontGateCentre();
      BackGateClose();
      if (1) {
        g_CurrentState = SEARCHING;
      }
      break;
    case HOME:
      // printf("Medium level");
      MoveForward(0);
      break;
    case SEARCHING:
      
      MoveForwardAvoid(10);
      if (GetWeightDetectionLeft() || GetWeightDetectionRight() || GetWeightDetectionCenter()) {
        g_CurrentState = WEIGHTCOLLECTION;
      } 

      frontGateCentre();
      BackGateClose();
      
      break;
    case WEIGHTCOLLECTION:
      // printf("High level");
      if (GetWeightDetectionLeft()) {
        TurnRight(8);
        RunCombineMotors(10);
      }
      if (GetWeightDetectionRight()) {
        TurnLeft(8);
        RunCombineMotors(10);
      }
      if (GetWeightDetectionCenter()) {
        MoveForwardAvoid(8);
        RunCombineMotors(10);
      }
      break;
    case RETURNHOME:
      // printf("High level");
      if (!g_moved){
        g_moved = MoveTo(0,0,10);
      }
      break;
  }
}