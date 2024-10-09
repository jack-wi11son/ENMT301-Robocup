/************************************
 *        smartmove.cpp       *
 *************************************/

 /* This is for functions and tasks for
  *  moving using sensor and encoder logic */


#include "smartmove.h"


#define DEADBAND_ANGLE 15 * 3.141592654  / 180 //+=angle in rads that it wont respond to
#define STUCK_THRESHOLD 300

//obstacles thressholds 
#define OBSTACLE_THRESHOLD 300
#define OBSTACLE_LEFT_THRESHOLD 200
#define OBSTACLE_RIGHT_THRESHOLD 200

#define MOVED_THRESHOLD 10

//postion globals in mm
int32_t g_XPos = 0;
int32_t g_YPos = 0;
int32_t g_LastOdom = 0;
float g_lastHeading = 0;

// globals for obstacle avoidance
bool g_obstacle = false;
bool g_obstacleRight = false;
bool g_obstacleLeft = false;
bool f_LeftAvoid = false;
bool f_RightAvoid = false;

// move to distance gloabls
int movegoal;
bool goalflag;

void CalcPos(void)
{
  int32_t currentOdom = GetOdom();
  float heading = GetHeadingRad();
  g_XPos += (currentOdom - g_LastOdom) * cos(g_lastHeading);
  g_YPos += (currentOdom - g_LastOdom) * sin(g_lastHeading);
  g_LastOdom = currentOdom;
  g_lastHeading = heading;
}

void resetHomePos(void)
{
  g_XPos = g_YPos = 0;
}

int GetXPos(void)
{
  return g_XPos;
}

int GetYPos(void)
{
  return g_YPos;
}

void CheckObstacles(void)
{
  g_obstacle = (TofcentreValue() < OBSTACLE_THRESHOLD);

  g_obstacleLeft = (TofleftValue() < OBSTACLE_LEFT_THRESHOLD);

  g_obstacleRight = (TofrightValue() < OBSTACLE_RIGHT_THRESHOLD);
}

/*
*Moves forward at full speed and avoids obstacles. moves into free space 
*/
void MoveForwardAvoid(int speed)
{
  int centre = TofcentreValue();
  int left = TofleftValue();
  int right = TofrightValue(); 
  // Serial.print(centre);
  // Serial.print("\t");
  // // Serial.print(left);
  // Serial.print("\t");
  // // Serial.print(right);
  // Serial.print("\n");


  if ((centre < 250) | (left < 150) | (right < 150)) {
    // Serial.println(TofcentreValue());
    if (centre < 50){
      // pole protocal
      MoveBackward(10);
      delay(500);

      TurnLeftForTime(10, 900);
    }
    if (left < STUCK_THRESHOLD && centre < STUCK_THRESHOLD && right < STUCK_THRESHOLD) {
      // MoveBackward(speed);
      TurnLeftForTime(10, 1800); 
    } else
    if (left < right) {
      TurnRight(speed);
    } else {
      TurnLeft(speed);
    }
  } else {
    MoveForward(speed);
  }
}

int MoveTo(int xPos, int yPos, int speed)
{
  Serial.print(TofleftValue());
  Serial.print("\t");
  Serial.println(TofrightValue());
  
  if (isHit()){
    MoveBackward(10);
    set_motor();
    delay(400);

    TurnLeftForTime(10, 900);
    ResetHitFalg();
  }

  int deltaX = (xPos - g_XPos);
  int deltaY = (yPos - g_YPos);

  float Distance = sqrt(deltaX * deltaX + deltaY * deltaY);
  if (Distance > MOVED_THRESHOLD) { 

    float Heading = atan2f(deltaY, deltaX);

    float currentHeading = GetHeadingRad();

    float headingDifference = Heading - currentHeading;
    if (headingDifference > PI) headingDifference -= 2 * PI;
    if (headingDifference < -PI) headingDifference += 2 * PI;

    CheckObstacles();

    if (TofcentreValue() < 50){
      // pole protocal
      MoveBackward(10);
      delay(500);

      TurnLeftForTime(10, 900);
    }

    // decides which way to turn based on most free space adn voids obstacles
    if (g_obstacle || g_obstacleLeft || g_obstacleRight || f_LeftAvoid || f_RightAvoid) {
      if (!f_LeftAvoid || !f_RightAvoid) {
        if (TofleftValue() > TofrightValue()) {
          f_RightAvoid = true;
        } else {
          f_LeftAvoid = true;
        }
      } 
      if (f_LeftAvoid) {
        if (g_obstacle) {
          TurnRight(speed);
        } else
        {
          MoveForward(speed);
          // set_motor();
          // delay(500);           // Clear past the obsticle

          if (!g_obstacleLeft){
            //delay(500);           // Clear past the obsticle
            f_LeftAvoid = false;
          }
        }
      } else if (f_RightAvoid)
      {
        if (g_obstacle) {
          TurnLeft(speed);
        } else
        {
          MoveForward(speed);
          // set_motor();
          // delay(500);           // Clear past the obsticle
          if (!g_obstacleRight)
          {
            //delay(500);           // Clear past the obsticle
            f_RightAvoid = false;
          }
        }
      }
    } else {
      if (headingDifference < -DEADBAND_ANGLE) {
        TurnLeft(speed);
      } else if (headingDifference > DEADBAND_ANGLE) {
        TurnRight(speed);
      } else {
        Serial.println("No Obstacle heading striaght");
        MoveForwardAvoid(speed);
      }
    }
    return 0;
  } else
  {
    return 1;
  }
  
}

int MoveForwardsDistance(int distance, int speed)
{
  if (!goalflag) {
    movegoal = GetOdom() + distance;
    goalflag = true;
    return 0;
  } else {
    if (movegoal > GetOdom()) {
        MoveForward(speed);
        return 0;
      } else {
        goalflag = false;
        return 1;
      }
    }

}

uint8_t checkRamp(void)
{
  if (TofbottomLeftValue() < 100 && TofbottomRightValue() < 100){
    MoveBackward(10);
    set_motor();
    delay(500);

    TurnLeftForTime(10, 800);
    return 1;
  } else {
    return 0;
  }
}

uint8_t checkAngle(void)
{
  uint8_t weight_flag = 0;
  if (GetAngleofAttack() > 8) {
    MoveBackward(10);
    set_motor();
    delay(500);

    TurnLeftForTime(8, 200);
    updateTof();
    weight_scan();
    if (GetWeightDetectionLeft() || GetWeightDetectionRight() || GetWeightDetectionCenter()) {
      weight_flag = 1;
    } else {
      TurnRightForTime(8, 400);
      updateTof();
      weight_scan();
      if (GetWeightDetectionLeft() || GetWeightDetectionRight() || GetWeightDetectionCenter()) {
        weight_flag = 1;
      }
    }
  }
  return weight_flag;
}