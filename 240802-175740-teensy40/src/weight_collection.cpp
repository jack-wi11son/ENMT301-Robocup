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
#define ERROR_THRESHOLD 15
#define DIST_TOF_ULTRA 120


bool isWeightDetected = false;


void weight_scan(/* whatever parameters */) 
{
  /* Use sensors to search for weights,
   * Switch to WEIGHT_FOUND state if a weight is found   */
  if (isWeightDetected) {
    Serial.println("weight detected\n");
  } else {
    Serial.println("no weight detected\n");
  }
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
  if ((GetUltrasoundLeft() < (TofcentreValue() - DIST_TOF_ULTRA)) && (GetUltrasoundLeft() < (GetUltrasoundRight() + ERROR_THRESHOLD))) {
      isWeightDetected = true;
  } else if ((GetUltrasoundRight() < (TofcentreValue() - DIST_TOF_ULTRA)) && (GetUltrasoundRight() < (GetUltrasoundLeft() + ERROR_THRESHOLD))) {
      isWeightDetected = true;
  } else if ((GetUltrasoundLeft() < (TofcentreValue() - DIST_TOF_ULTRA)) && (GetUltrasoundRight() < (TofcentreValue() - DIST_TOF_ULTRA))) {
      isWeightDetected = true;
  } else {
      isWeightDetected = false;
  }
}

bool GetWeightDetection(void)
{
  return isWeightDetected;
}

void collect_weight()
{
  /* When ready, collect the weight */
   Serial.println("Collecting weight \n");
}


