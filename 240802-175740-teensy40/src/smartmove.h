
/************************************
 *        smartmove.h       *
 *************************************/

 /* This header is for functions and tasks for
  *  moving using sensor and encoder logic  */

#ifndef SMARTMOVE_H_
#define SMARTMOVE_H_

#include "sensors.h"
#include "motors.h"
#include "Arduino.h"

void CalcPos(void);

void resetHomePos(void);

int GetXPos(void);

int GetYPos(void);

void CheckObstacles(void);

void MoveForwardAvoid(int speed);

int MoveTo(int xPos, int yPos, int speed);

int MoveForwardsDistance(int distance, int speed);

uint8_t checkRamp(void);

#endif /* SMARTMOVE_H_ */
