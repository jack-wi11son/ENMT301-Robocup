/************************************
 *        smartmove.cpp       *
 *************************************/

 /* This is for functions and tasks for
  *  moving using sensor and encoder logic */


#include "smartmove.h"
#include "sensors.h"
#include "motors.h"
#include "Arduino.h"

#define DEADBAND_ANGLE 15 * 3.141592654  / 180 //+=angle in rads that it wont respond to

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
void MoveForwardAvoid(int speed)
{
  if ((TofcentreValue() < 500) | (TofleftValue() < 100) | (TofrightValue() < 100)) {
    if (TofleftValue() > TofrightValue()) {
      TurnRight(speed);
    } else {
      TurnLeft(speed);
    }
  } else {
    MoveForward(speed);
  }
}

void MoveTo(int xPos, int yPos, int speed)
{
  int deltaX = (xPos - g_XPos);
  int deltaY = (yPos - g_YPos);

  float Distance = sqrt(deltaX * deltaX + deltaY * deltaY);
  if (Distance > 20){
    float Heading;

    if ((deltaY > 0) & (deltaX > 0)) {
      Heading = atan((deltaY / deltaX) + PI) + PI;
    } else if ((deltaY > 0) & (deltaX < 0)) {
      Heading = atan((deltaY / deltaX) + PI);
    } else if  ((deltaY < 0) & (deltaX > 0)) {
      Heading = atan((deltaY / deltaX)) + PI;
    } else {
        Heading = atan2(deltaY, deltaX);
    }


    if ((Heading - GetHeadingRad()) < -1 * DEADBAND_ANGLE){
      Serial.print("left");
      TurnLeft(speed);
    } else if ((Heading - GetHeadingRad()) > DEADBAND_ANGLE) {
          Serial.print("right");
      TurnRight(speed);
    } else {
          Serial.print("forwards \n");
      MoveForwardAvoid(speed);
    }
  }
}