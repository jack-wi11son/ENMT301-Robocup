//************************************
//         sensors.h     
//************************************

#ifndef SENSORS_H_
#define SENSORS_H_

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

#endif /* SENSORS_H_ */
