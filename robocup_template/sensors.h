//************************************
//         sensors.h     
//************************************

#ifndef SENSORS_H_
#define SENSORS_H_

// Read ultrasonic value
void read_ultrasonic(/* Parameters */);

// Read infrared value
void read_infrared(/* Parameters */);

void read_colour(/* Parameters */);

// Pass in data and average the lot
void sensor_average(/* Parameters */);

//Init and starts tof senors
void TofSensorInit(void);

//prints tof readings to serial
void PrintTofSerial(void);

int TofcentreValue (void);

#endif /* SENSORS_H_ */
