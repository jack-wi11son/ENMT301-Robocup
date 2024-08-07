/************************************
 *        weight_collection.cpp       *
 *************************************/

 /* This is for functions and tasks for
  *  finding and collecting weights  */


#include "weight_collection.h"
#include "Arduino.h"
#include "sensors.h"

bool isWeightDetected = false;
int max_ultrasound_dist = 4000;

void weight_scan(/* whatever parameters */) 
{
  /* Use sensors to search for weights,
   * Switch to WEIGHT_FOUND state if a weight is found   */
  if (isWeightDetected) {
    Serial.println("weight detected\n");
  } else {
    Serial.println("no weight detected\n");
  }


  if (GetUltrasoundLeft() < max_ultrasound_dist && GetUltrasoundRight() < max_ultrasound_dist) {
    if (GetUltrasoundLeft() > 169 && GetUltrasoundRight() > 169) {
      if (TofcentreValue() > GetUltrasoundLeft() + 110 && TofcentreValue() > GetUltrasoundRight() + 150) {
      isWeightDetected = true;
      }
    } else if ((GetUltrasoundLeft() > 169) ^ (GetUltrasoundRight() > 169)) {
      isWeightDetected = true;
    }
  } 
}

void collect_weight()
{
  /* When ready, collect the weight */
   Serial.println("Collecting weight \n");
}


