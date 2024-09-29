/************************************
 *        weight_collection.cpp       *
 *************************************/

 /* This is for functions and tasks for
  *  finding and collecting weights  */


#include "weight_collection.h"
#include "Arduino.h"
#include "sensors.h"


#define MAX_TOF_DIST               500
#define ERROR_THRESHOLD            200 
#define CENTRE_ERROR               150
#define DIST_TOF_ULTRA             115
#define MAX_ULTRA_DIFF             100



bool isWeightDetected = false;
bool isWeightDetectedLeft = false;
bool isWeightDetectedRight = false;
bool isWeightDetectedCenter = false;


// Ultrasounds angled in so if left sensor detects weight that right sensor doesn't -> rotate right not left

void setWeightDetection(bool center, bool left, bool right) {
    isWeightDetected = center || left || right;
    isWeightDetectedCenter = center;
    isWeightDetectedLeft = left;
    isWeightDetectedRight = right;
}

void weight_scan() {
  int tofbottomleft = TofbottomLeftValue();
  int tofbottomright = TofbottomRightValue();
  int tofCentre = TofcentreValue();
  // assmue no weights
  setWeightDetection(false, false, false);
  // check if too far away 
  if ((tofbottomleft > MAX_TOF_DIST) && (tofbottomright > MAX_TOF_DIST)) {
    setWeightDetection(false, false, false);
    return;
  }
  if ((((tofbottomleft + tofbottomright)/2) < max(tofbottomleft, tofbottomright) + CENTRE_ERROR) 
        && (((tofbottomleft + tofbottomright)/2) > max(tofbottomleft, tofbottomright) - CENTRE_ERROR) 
        && (((tofbottomleft + tofbottomright)/2) + ERROR_THRESHOLD < tofCentre)) {
    setWeightDetection(true, false, false);
  } else if (tofbottomleft + ERROR_THRESHOLD < tofCentre) {
    setWeightDetection(false, true, false);
  } else if (tofbottomright + ERROR_THRESHOLD < tofCentre) {
    setWeightDetection(false, false, true);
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
  // Serial.println("Collecting weight \n");
}


