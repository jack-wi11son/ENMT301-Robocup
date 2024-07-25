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

// Read ultrasonic value
void read_ultrasonic(void);

// Read infrared value
void read_infrared(void);

void read_colour(void);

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

<<<<<<< HEAD
=======
float GetHeadingDeg(void);

float GetHeadingRad(void);
>>>>>>> 07e21f517c520d4e4f355cb80963cc2003b54729

#endif /* SENSORS_H_ */
