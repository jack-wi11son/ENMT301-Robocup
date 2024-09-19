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
  WEIGHTDETECTION,
  WEIGHTCOLLECTION,
  RETURNHOME,
};

#define RUN_TIME 1000*60

enum states g_CurrentState = HOME;

int g_moved = 0;
int num_weights = 0;

bool flag_collection false;
int firstOdom;

void runStateMachine(void) 
{
//   if (millis() > RUN_TIME) {
//     g_CurrentState = RETURNHOME;
//   }
  Serial.println(g_CurrentState);
  switch (g_CurrentState) {
    case START:
      Serial.println("Start State \n");
     // frontGateCentre();
   //   BackGateClose();
      if (1) {
        g_CurrentState = SEARCHING;
      }
      break;
    case HOME:
      // printf("Medium level");
      // MoveForward(0);
      Serial.println();
      Serial.print('\t');
      Serial.print(get_infrared());
      Serial.println();
      break;

    case SEARCHING:
      MoveForwardAvoid(10);
      if (GetWeightDetectionLeft() || GetWeightDetectionRight() || GetWeightDetectionCenter()) {
        g_CurrentState = WEIGHTCOLLECTION;
      } 
      //frontGateCentre();
     // BackGateClose();
      
      break;
    case WEIGHTDETECTION:
      if (num_weights == 3) {
        g_CurrentState = RETURNHOME;
      }
      if (GetWeightDetectionLeft()) {
        TurnLeft(10);
      }
      if (GetWeightDetectionRight()) {
        TurnRight(10);
      }
      if (GetWeightDetectionCenter()) {
        while (!get_infrared()) {
          MoveForwardAvoid(10);
          // RunCombineMotors(10);
        }
        if (get_infrared()) {
          if (get_inductive()) {
            // frontGateHalfOpen();
            MoveForward(7);
            // frontGateClose();
            num_weights++;
          } else {
            // frontGateClose();
          }
          g_CurrentState = SEARCHING;
        }

      }
      break;

    case WEIGHTCOLLECTION:
    //  pick up weight 
    if (!flag_collection)
    {
      flag_collection = true;
      firstOdom = GetOdom()
    }
    if (GetOdom() >= firstOdom + 200  || get_infrared())
    {
      // check real weight
      if (get_inductive)
      {
        frontGateOpen()
        
      }
      else
      {
        frontGateClose()
      }
    }
    break;
    case RETURNHOME:
      // printf("High level");
      if (!g_moved){
        g_moved = MoveTo(0,0,10);
      }
      if (num_weights == 3) {
          float heading = GetHeadingDeg();
          float target_heading = fmod(heading + 180, 360.0);  // Normalize to [0, 360)
          SetHeadingDeg(target_heading);
          BackGateOpen();
      }
      g_CurrentState = START;
      

      break;
  }
}