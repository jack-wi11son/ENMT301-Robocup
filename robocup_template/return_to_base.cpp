//************************************
//         return_to_base.cpp       
//************************************

 // This file contains functions used to return to and
 // detect bases

#include "return_to_base.h"
#include "Arduino.h"

#include "motors.h"
#include "sensors.h"

// Local definitions
#define DEADBAND_ANGLE 10 * 3.141592654  / 180 //+=angle in rads that it wont respond to 

//postion globals in mm
int32_t g_XPos = 0;
int32_t g_YPos = 0;
int32_t g_LastOdom = 0;
float g_lastHeading = 0;

//Home globals 
float g_HeadingHome;
int32_t g_DistanceHome;

// Return to home base
void return_to_base(void){
  Serial.println("Returning to base \n");
  if ((GetHeadingRad() - g_HeadingHome) > DEADBAND_ANGLE){
    MoveLeft(8);
  } else if ((GetHeadingRad() - g_HeadingHome) < DEADBAND_ANGLE) {
    MoveRight(8);
  } else {
    MoveForward(8);
  }

}

// Detect what base (if any) the robot is above
void detect_base(/* Parameters */){
  Serial.println("Base detected \n");
}

// Unload weights in home base
void unload_weights(/* Parameters */){
  Serial.println("Unloading weights \n");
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

