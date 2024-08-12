/************************************
 *        weight_collection.cpp       *
 *************************************/

 /* This is for functions and tasks for
  *  finding and collecting weights  */


#include "weight_collection.h"
#include "Arduino.h"
#include "sensors.h"


#define MAX_ULTRASOUND_DIST 4000
#define WEIGHT_DETECTED_THRESHOLD 200
#define TOF_WALL_THRESHOLD 400
#define ERROR_THRESHOLD 20
#define DIST_TOF_ULTRA 120


bool isWeightDetected = false;
bool isWeightDetectedLeft = false;
bool isWeightDetectedRight = false;
bool isWeightDetectedCenter = false;



void weight_scan(/* whatever parameters */) 
{
  /* Use sensors to search for weights,
   * Switch to WEIGHT_FOUND state if a weight is found   */
  // if (isWeightDetected) {
  //   Serial.println("weight detected\n");
  // } else {
  //   Serial.println("no weight detected\n");
  // }
  Serial.print(GetUltrasoundLeft());
  Serial.print("\t");
  Serial.println(GetUltrasoundRight());
  

  // if (GetUltrasoundLeft() < MAX_ULTRASOUND_DIST && GetUltrasoundRight() < MAX_ULTRASOUND_DIST) {
  //   if (GetUltrasoundLeft() > 169 && GetUltrasoundRight() > 169) {
  //     if (TofcentreValue() > GetUltrasoundLeft() + 110 && TofcentreValue() > GetUltrasoundRight() + 150) {
  //     isWeightDetected = true;
  //     }
  //   } else if ((GetUltrasoundLeft() > 169) ^ (GetUltrasoundRight() > 169)) {
  //     isWeightDetected = true;
  //   }
  // } 
  if ((GetUltrasoundLeft() < (TofcentreValue() - DIST_TOF_ULTRA - ERROR_THRESHOLD)) && (GetUltrasoundLeft() < (GetUltrasoundRight() + ERROR_THRESHOLD))) {
      isWeightDetected = true;
      isWeightDetectedLeft = true;
      isWeightDetectedRight = false;
      isWeightDetectedCenter = false;
      Serial.println("left");
  } else if ((GetUltrasoundRight() < (TofcentreValue() - DIST_TOF_ULTRA - ERROR_THRESHOLD)) && (GetUltrasoundRight() < (GetUltrasoundLeft() + ERROR_THRESHOLD))) {
      isWeightDetected = true;
      isWeightDetectedRight = true;
      isWeightDetectedLeft = false;
      isWeightDetectedCenter = false;
      Serial.println("right");
  } else if ((GetUltrasoundLeft() < (TofcentreValue() - DIST_TOF_ULTRA - ERROR_THRESHOLD)) && (GetUltrasoundRight() < (TofcentreValue() - DIST_TOF_ULTRA))) {
      isWeightDetected = true;
      isWeightDetectedCenter = true;
      isWeightDetectedLeft = false;
      isWeightDetectedRight = false;
      Serial.println("forward");
  } else {
      isWeightDetected = false;
  }
}

bool GetWeightDetection(void)
{
  return isWeightDetected;
}

bool GetWeightDetectionLeft(void)
{
  return isWeightDetectedLeft;
}

bool GetWeightDetectionRight(void)
{
  return isWeightDetectedRight;
}

bool GetWeightDetectionCenter(void)
{
  return isWeightDetectedCenter;
}

void collect_weight()
{
  /* When ready, collect the weight */
   Serial.println("Collecting weight \n");
}


