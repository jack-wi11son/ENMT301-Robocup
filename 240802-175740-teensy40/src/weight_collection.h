
/************************************
 *        weight_collection.h       *
 *************************************/

 /* This header is for functions and tasks for
  *  finding and collecting weights  */

#ifndef WEIGHT_COLLECTION_H_
#define WEIGHT_COLLECTION_H_

#include <Servo.h>                  //control the DC motors
//#include <Herkulex.h>               //smart servo
#include <Wire.h>                   //for I2C and SPI
#include "Arduino.h"

#include "sensors.h"               //will need sensor library to detect weights


//states for swapping between searching and collecting
#define NO_WEIGHT               0   
#define WEIGHT_FOUND            1


void setWeightDetection(bool center, bool left, bool right, const char* direction);

bool isObjectDetectedByUltrasound(int, int);

void weight_scan(void);

bool GetWeightDetection(void);

bool GetWeightDetectionLeft(void);

bool GetWeightDetectionRight(void);

bool GetWeightDetectionCenter(void);

void collect_weight();



#endif /* WEIGHT_COLLECTION_H_ */
