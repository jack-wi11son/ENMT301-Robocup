/************************************
 *        weight_collection.cpp       *
 *************************************/

 /* This is for functions and tasks for
  *  finding and collecting weights  */


#include "weight_collection.h"
#include "Arduino.h"
#include "sensors.h"


#define MAX_ULTRASOUND_DIST        4000
#define MAX_TOF_DIST               800
#define ERROR_THRESHOLD            20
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

bool isObjectDetectedByUltrasound(int ultrasoundValue, int tofValue) {
    return ultrasoundValue < (tofValue - DIST_TOF_ULTRA);
}

void weight_scan() {
    int ultrasoundLeft = GetUltrasoundLeft();
    int ultrasoundRight = GetUltrasoundRight();
    int tofCenter = TofcentreValue();
    //Serial.println("Collecting weight \n");
    

    if (tofCenter > MAX_TOF_DIST) {
        tofCenter = MAX_TOF_DIST;
    }

   // Serial.println(tofCenter);
   //Left Sensor -> Rotate RIGHT is using convention of ultrasound sensors facing inwards

    if (1) { // isObjectDetectedByUltrasound(ultrasoundLeft, tofCenter) && isObjectDetectedByUltrasound(ultrasoundRight, tofCenter)
    //Serial.println(ultrasoundLeft);
   // Serial.println(ultrasoundRight);
        if (ultrasoundLeft < ultrasoundRight) {
            setWeightDetection(false, true, false);
            Serial.println("Left Sensor -> Rotate RIGHT");
        } else if (ultrasoundRight < (ultrasoundLeft - MAX_ULTRA_DIFF)) {
            setWeightDetection(false, false, true);
            Serial.println("Right Sensor -> Rotate LEFT");
        }  else {
            setWeightDetection(true, false, false);
           // Serial.println("Move forward");
        }
    }      else if (isObjectDetectedByUltrasound(ultrasoundLeft, tofCenter) && !isObjectDetectedByUltrasound(ultrasoundRight, tofCenter)) {
        setWeightDetection(false, true, false);
        Serial.println("Left Sensor -> Rotate RIGHT");
    } else if (isObjectDetectedByUltrasound(ultrasoundRight, tofCenter) && !isObjectDetectedByUltrasound(ultrasoundLeft, tofCenter)) {
        setWeightDetection(false, false, true);
        Serial.println("Right Sensor -> Rotate LEFT");
    } else {
        setWeightDetection(false, false, false);
        Serial.println( "No Object Detected");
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


