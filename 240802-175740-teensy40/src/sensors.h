//************************************
//         sensors.h     
//************************************



#ifndef SENSORS_H_
#define SENSORS_H_


#include "Arduino.h"

#include <Wire.h>
#include <VL53L1X.h>
#include <SparkFunSX1509.h>

#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include <Adafruit_TCS34725.h>

// Read ultrasonic value
void read_ultrasonic(void);

// Read infrared value
void read_infrared(void);

// Pass in data and average the lot
void sensor_average(void);

//Init and starts tof senors
void TofSensorInit(void);

//prints tof readings to serial
void PrintTofSerial(void);

int TofcentreValue (void);

int TofleftValue (void);

int TofrightValue (void);

void IMUsetup(void);

void IMUloop(void);

void IMUprintEvent(sensors_event_t* event);

float GetHeadingDeg(void);

float GetHeadingRad(void);

long microsecondsToCentimeters(long microseconds);

void UltrasoundSetup(void);

void UltrasoundLoop(void);

int GetUltrasoundLeft(void);

int GetUltrasoundRight(void);

void filterData(long* acm , long* bcm);

void colourSetup(void);

void read_colour(void);

#endif /* SENSORS_H_ */
