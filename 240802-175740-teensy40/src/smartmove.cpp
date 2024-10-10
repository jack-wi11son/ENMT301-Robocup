/************************************
 *        smartmove.cpp       *
 *************************************/

 /* This is for functions and tasks for
  *  moving using sensor and encoder logic */


#include "smartmove.h"
#include "return_to_base.h"


#define DEADBAND_ANGLE 15 * 3.141592654  / 180 //+=angle in rads that it wont respond to
#define STUCK_THRESHOLD 200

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
int g_ObstacleFreeTime = 0;
enum ObstacleAvoidance_t {
  NO_OBSTACLE,
  OBSTACLE,
  LEFT_AVOID,
  RIGHT_AVOID,
};
enum ObstacleAvoidance_t g_ObstacleAvoidance = NO_OBSTACLE;
#define TURN_BACK_DELAY 500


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

  if ((g_obstacle || g_obstacleLeft || g_obstacleRight) && (g_ObstacleAvoidance == NO_OBSTACLE)){
    g_ObstacleAvoidance = OBSTACLE;
  }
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
      Serial.println("POLE");
      // pole protocal
      MoveBackward(10);
      delay(500);

      TurnLeftForTime(10, 900);
    } else if (left < STUCK_THRESHOLD && centre < STUCK_THRESHOLD && right < STUCK_THRESHOLD) {
      // MoveBackward(speed);
      TurnLeftForTime(10, 1800); 
      Serial.println("STUCK");
    } else if (left < right) {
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
  Serial.println(g_ObstacleAvoidance);
  
  if (isHit()){
    MoveBackward(10);
    set_motor();
    delay(400);

    TurnLeftForTime(10, 900);
    ResetHitFalg();
  }

  int deltaX = (xPos - g_XPos);
  int deltaY = (yPos - g_YPos);

  // float Distance = sqrtf(deltaX * deltaX + deltaY * deltaY);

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

  switch (g_ObstacleAvoidance)
  {
  case NO_OBSTACLE:
    if (headingDifference < -DEADBAND_ANGLE) {
      TurnLeft(speed);
    } else if (headingDifference > DEADBAND_ANGLE) {
      TurnRight(speed);
    } else {
      Serial.println("No Obstacle heading striaght");
      MoveForwardAvoid(speed);
    }
    break;

  case OBSTACLE:
    Serial.println("obstacle");
    if (TofleftValue() > TofrightValue()) {
        g_ObstacleAvoidance = RIGHT_AVOID;
      } else {
        g_ObstacleAvoidance = LEFT_AVOID;
      }
    break;

  case LEFT_AVOID:
    if (g_obstacle) {
        TurnRight(speed);
        Serial.println("turn right");
      } else {
        MoveForwardAvoid(speed);
        if (!g_obstacleLeft){
          if (g_ObstacleFreeTime == 0){
            g_ObstacleFreeTime = millis();
          } else if (millis() > (g_ObstacleFreeTime + TURN_BACK_DELAY)){
            Serial.println("free left");
            g_ObstacleAvoidance = NO_OBSTACLE;
            g_ObstacleFreeTime = 0;
          }
        }
      }
    break;

  case RIGHT_AVOID:
    if (g_obstacle) {
        TurnLeft(speed);
        Serial.println("turn left");
      } else {
        MoveForwardAvoid(speed);
        if (!g_obstacleRight) {
          if (g_ObstacleFreeTime == 0){
            g_ObstacleFreeTime = millis();
          } else if (millis() > (g_ObstacleFreeTime + TURN_BACK_DELAY)){
            Serial.println("free right");
            g_ObstacleAvoidance = NO_OBSTACLE;    
            g_ObstacleFreeTime = 0;
          }
        }
      }
    break;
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
    updateTof();
    if (TofleftValue() > TofrightValue()){
      TurnLeftForTime(10, 1200);
    } else {
      TurnRightForTime(10, 1200);
    }
    IMUloop();
    updateTof();
    Serial.println("RAMP");
    return 1;
  } else {
    return 0;
  }
}

uint8_t checkAngle(void)
{
  uint8_t weight_flag = 0;
  if (GetAngleofAttack() > 4 && GetDisHome() > 500 ) {
    Serial.println("ANGLE");
    MoveBackward(10);
    set_motor();
    delay(500);
    updateTof();
    if (TofleftValue() > TofrightValue()){
      TurnLeftForTime(10, 1200);
    } else {
      TurnRightForTime(10, 1200);
    }
    IMUloop();
    updateTof();
    // updateTof();
    // weight_scan();
    // if (GetWeightDetectionLeft() || GetWeightDetectionRight() || GetWeightDetectionCenter()) {
    //   weight_flag = 1;
    // } else {
    //   TurnRightForTime(8, 400);
    //   updateTof();
    //   weight_scan();
    //   if (GetWeightDetectionLeft() || GetWeightDetectionRight() || GetWeightDetectionCenter()) {
    //     weight_flag = 1;
    //   }
    // }
  }
  return weight_flag;
}