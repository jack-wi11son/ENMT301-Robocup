//************************************
//         return_to_base.cpp       
//************************************

 // This file contains functions used to return to and
 // detect bases

#include "return_to_base.h"
#include "Arduino.h"

#include "motors.h"
#include "sensors.h"
#include "smartmove.h"

// Local definitions
#define DEADBAND_ANGLE 15 * 3.141592654  / 180 //+=angle in rads that it wont respond to 



//Home globals 
float g_HeadingHome;
int32_t g_DistanceHome;

#define HOME_ERROR 10
int homeColour[3];


// Return to home base
void return_to_base(void){
  if ((g_HeadingHome - GetHeadingRad()) < -1 * DEADBAND_ANGLE){
    Serial.print("left");
    TurnLeft(8);
  } else if ((g_HeadingHome - GetHeadingRad()) > DEADBAND_ANGLE) {
        Serial.print("right");
    TurnRight(8);
  } else {
        Serial.print("forwards \n");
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



/*
* Calculates the distance and heading to home assumeing home is 0,0 from start.
* This is Computational heavy 
*/
void CalcHome(void)
{
  int XPos = GetXPos();
  int YPos = GetYPos();

  g_DistanceHome = sqrt(XPos * XPos + YPos * YPos);

  if ((YPos > 0) & (XPos > 0)) {
    g_HeadingHome = atan((-YPos / -XPos) + PI) + PI;
  } else if ((YPos > 0) & (XPos < 0)) {
    g_HeadingHome = atan((-YPos / -XPos) + PI);
  } else if  ((YPos < 0) & (XPos > 0)) {
    g_HeadingHome = atan((-YPos / -XPos)) + PI;
  } else {
      g_HeadingHome = atan2(-YPos, -XPos);
  }
}

int32_t GetDisHome(void)
{
  return g_DistanceHome;
}

void setHomeColour(void)
{
  read_colour();
  int* colour = getColour(); 
  memcpy(homeColour, colour, 3 * sizeof(int)); 
}

int isHome(void)
{
  int* colour = getColour();

  return((abs(colour[0]-homeColour[0]) <= HOME_ERROR )
          && (abs(colour[1]-homeColour[1]) <= HOME_ERROR)
          && (abs(colour[2]-homeColour[2]) <= HOME_ERROR));
}


