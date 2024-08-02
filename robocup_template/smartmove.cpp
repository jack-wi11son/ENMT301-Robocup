/************************************
 *        smartmove.cpp       *
 *************************************/

 /* This is for functions and tasks for
  *  moving using sensor and encoder logic */


#include "smartmove.h"
#include "sensors.h"
#include "motors.h"
#include "Arduino.h"

//postion globals in mm
int32_t g_XPos = 0;
int32_t g_YPos = 0;
int32_t g_LastOdom = 0;
float g_lastHeading = 0;


void CalcPos(void)
{
  int32_t currentOdom = GetOdom();
  float heading = GetHeadingRad();
  g_XPos += (currentOdom - g_LastOdom) * cos(g_lastHeading);
  g_YPos += (currentOdom - g_LastOdom) * sin(g_lastHeading);
  g_LastOdom = currentOdom;
  g_lastHeading = heading;
}

int GetXPos(void)
{
  return g_XPos;
}

int GetYPos(void)
{
  return g_YPos;
}

/*
*Moves forward at full speed and avoids obstacles. moves into free space 
*/
void MoveForwardAvoid(void)
{
  if ((TofcentreValue() < 500) | (TofleftValue() < 100) | (TofrightValue() < 100)) {
    if (TofleftValue() > TofrightValue()) {
      TurnRight(10);
    } else {
      TurnLeft(10);
    }
  } else {
    MoveForward(10);
  }
}

void MoveTo(int xPos, int yPos, int speed)
{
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


  if ((g_HeadingHome - GetHeadingRad()) < -1 * DEADBAND_ANGLE){
    Serial.print("left");
    TurnLeft(speed);
  } else if ((g_HeadingHome - GetHeadingRad()) > DEADBAND_ANGLE) {
        Serial.print("right");
    TurnRight(speed);
  } else {
        Serial.print("forwards \n");
    MoveForward(speed);
  }
}