//************************************
//         sensors.h     
//************************************



#ifndef SENSORS_H_
#define SENSORS_H_


#include "Arduino.h"
#include <stdbool.h>

#include <Wire.h>
#include <VL53L1X.h>
#include <VL53L0X.h>
#include <SparkFunSX1509.h>

#include <Adafruit_Sensor.h>
#include <Adafruit_BNO055.h>
#include <utility/imumaths.h>
#include <Adafruit_TCS34725.h>

#define START_BUTTON 26

// Read ultrasonic value
void read_ultrasonic(void);

// Init Digital IR sensor
void init_infrared(void);

// Read infrared value
void read_infrared(void);

// Retrieve infrared value
bool get_infrared(void);

// Init Inductive Prox. sensor
void init_inductive(void);

// Read inductive value
void read_inductive(void);

// Retrieve inductive value
bool get_inductive(void);

// Pass in data and average the lot
void sensor_average(void);

//Init and starts tof senors
void TofSensorInit(void);

//prints tof readings to serial
void PrintTofSerial(void);

void updateTof(void);

int TofcentreValue(void);

int TofLeftCentreValue (void);

int TofRightCentreValue (void);

int TofleftValue (void);

int TofrightValue (void);

int TofbottomLeftValue (void);

int TofbottomRightValue (void);

void IMUsetup(void);

void IMUloop(void);

void IMUFastLoop(void);

uint8_t isHit(void);

void ResetHitFalg(void);

void IMUprintEvent(sensors_event_t* event);

float GetHeadingDeg(void);

float GetHeadingRad(void);

float GetAngleofAttack(void);

long microsecondsToCentimeters(long microseconds);

void UltrasoundSetup(void);

void UltrasoundLoop(void);

int GetUltrasoundLeft(void);

int GetUltrasoundRight(void);

void filterData(long* acm , long* bcm);

void colourSetup(void);

void read_colour(void);

int* getColour(void);

#endif /* SENSORS_H_ */
