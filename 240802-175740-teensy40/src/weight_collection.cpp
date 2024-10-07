/************************************
 *        weight_collection.cpp       *
 *************************************/

 /* This is for functions and tasks for
  *  finding and collecting weights  */


#include "weight_collection.h"
#include "Arduino.h"
#include "sensors.h"


#define MAX_TOF_DIST               1200
#define ERROR_THRESHOLD            200 
#define CENTRE_ERROR               150
#define DIST_TOF_ULTRA             115


bool isWeightDetected = false;
bool isWeightDetectedLeft = false;
bool isWeightDetectedRight = false;
bool isWeightDetectedCenter = false;

// Colour Sensor Globals
int playColour[3] = {108,73,64};
#define COLOUR_ERROR 20



void setWeightDetection(bool center, bool left, bool right) {
    isWeightDetected = center || left || right;
    isWeightDetectedCenter = center;
    isWeightDetectedLeft = left;
    isWeightDetectedRight = right;
}

void weight_scan() {

  //Getting tof values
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

  if ((((tofbottomleft + tofbottomright) / 2) < max(tofbottomleft, tofbottomright) + CENTRE_ERROR) 
        && (((tofbottomleft + tofbottomright)/2) > max(tofbottomleft, tofbottomright) - CENTRE_ERROR) 
        && (((tofbottomleft + tofbottomright)/2) + ERROR_THRESHOLD < tofCentre)) {
    setWeightDetection(true, false, false);
    // Weight detected by both bottom weights 
  } else if (tofbottomleft + ERROR_THRESHOLD < tofCentre) {
    setWeightDetection(false, true, false);
    // Weight detected by left tof
  } else if (tofbottomright + ERROR_THRESHOLD < tofCentre) {
    setWeightDetection(false, false, true);
    // Weight detected by right tof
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

void setPlayColour(void)
{
  read_colour();
  int* colour = getColour(); 
  memcpy(playColour, colour, 3 * sizeof(int)); 
}

int isPlay(void)
{
  int* colour = getColour();
  return((abs(colour[0]-playColour[0]) <= COLOUR_ERROR )
          && (abs(colour[1]-playColour[1]) <= COLOUR_ERROR)
          && (abs(colour[2]-playColour[2]) <= COLOUR_ERROR));
}

