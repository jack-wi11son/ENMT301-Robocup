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

#include <stdint.h>
#include <math.h>

enum states {
  START,
  HOME,
  SEARCHING,
  WEIGHTCOLLECTED
};

enum states g_CurrentState = START;

//postion globals in mm
int32_t g_XPos = 0;
int32_t g_YPos = 0;
int32_t g_LastOdom = 0;
float g_lastHeading = 0;

//Home globals 
float g_HeadingHome;
int32_t g_DistanceHome;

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
  if ((TofcentreValue() < 500) | (TofleftValue() < 100) | (TofrightValue() < 100)) {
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
  int32_t currentOdom = GetOdom();
  float heading = GetHeadingRad();
  g_XPos += (currentOdom - g_LastOdom) * cos(g_lastHeading);
  g_YPos += (currentOdom - g_LastOdom) * sin(g_lastHeading);
  g_LastOdom = currentOdom;
  g_lastHeading = heading;
}

/*
* Calculates the distance and heading to home assumeing home is 0,0 from start.
* This is Computational heavy 
*/
void CalcHome(void)
{
  g_DistanceHome = sqrt(g_XPos * g_XPos + g_YPos * g_YPos);
  g_HeadingHome = atan2(-g_YPos, -g_XPos);
}


