//************************************
//         sensors.cpp       
//************************************

 // This file contains functions used to read and average
 // the sensors.


#include "sensors.h"

//Digital IR pin
const uint8_t infrared_pin = 21;
static bool infrared_value = 0;

//Inductive Proximity Sensor
const uint8_t inductive_pin = 20;
static bool inductive_value = 0;



const byte SX1509_ADDRESS = 0x3F;
#define VL53L0X_ADDRESS_START 0x30
#define VL53L1X_ADDRESS_START 0x35


// The number of sensors in your system.
const uint8_t sensorCountL0 = 2;
const uint8_t sensorCountL1 = 4;

// The Arduino pin connected to the XSHUT pin of each sensor.
const uint8_t xshutPinsL0[8] = {7,2,5,6,7};
const uint8_t xshutPinsL1[8] = {0,1,3,4};

SX1509 io; // Create an SX1509 object to be used throughout
VL53L0X sensorsL0[sensorCountL0];
VL53L1X sensorsL1[sensorCountL1];

int Tofarray[6] = {0};



// Check I2C device address and correct line below (by default address is 0x29 or 0x28)
//                                   id, address, wire
Adafruit_BNO055 bno = Adafruit_BNO055(55, 0x28, &Wire1);


// colour sensor setup
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);
TwoWire *theWire = &Wire1;


// Ultrasound sensor pins
const int AtrigPin = 32;
const int AechoPin = 33;

const int BtrigPin = 30;
const int BechoPin = 31;

int g_ultrsoundLeft;
int g_ultrasoundRight;

#define MAX_ULTRASOUND_DIST 4000

//globals for IMU DATA
float g_headingDeg;
float g_angleOfAttack;
float g_XAccel;
float g_XAccelPrev;
#define OBS_HIT_THRESHOLD 0.6 * 9.81
uint8_t g_hitflag =0;
// float g_YAccel;

//global buffers for ultrasonic filter
#define BUFFER_SIZE 16
long g_acmbuffer[BUFFER_SIZE];
long g_bcmbuffer[BUFFER_SIZE];
int write_index = 0;

// colour array
int g_currentcolour[3];

void TofSensorInit(void){

  io.begin(SX1509_ADDRESS);

  Wire.begin();
  Wire.setClock(400000); // use 400 kHz I2C

  // Disable/reset all sensors by driving their XSHUT pins low.
  for (uint8_t i = 0; i < 8; i++)
  {
    io.pinMode(xshutPinsL0[i], OUTPUT);
    io.digitalWrite(xshutPinsL0[i], LOW);
    io.pinMode(xshutPinsL1[i], OUTPUT);
    io.digitalWrite(xshutPinsL1[i], LOW);
  }

  // L1 Enable, initialize, and start each sensor, one by one.
  for (uint8_t i = 0; i < sensorCountL1; i++)
  {
    // Stop driving this sensor's XSHUT low. This should allow the carrier
    // board to pull it high. (We do NOT want to drive XSHUT high since it is
    // not level shifted.) Then wait a bit for the sensor to start up.
    //pinMode(xshutPins[i], INPUT);
    io.digitalWrite(xshutPinsL1[i], HIGH);
    delay(10);

    sensorsL1[i].setTimeout(500);
    if (!sensorsL1[i].init())
    {
      Serial.print("Failed to detect and initialize sensor L1 ");
      Serial.println(i);
      while (1);
    }

    // Each sensor must have its address changed to a unique value other than
    // the default of 0x29 (except for the last one, which could be left at
    // the default). To make it simple, we'll just count up from 0x2A.
    sensorsL1[i].setAddress(VL53L1X_ADDRESS_START + i);

    sensorsL1[i].startContinuous(50);
  }

  // L0 Enable, initialize, and start each sensor, one by one.
  for (uint8_t i = 0; i < sensorCountL0; i++)
  {
    // Stop driving this sensor's XSHUT low. This should allow the carrier
    // board to pull it high. (We do NOT want to drive XSHUT high since it is
    // not level shifted.) Then wait a bit for the sensor to start up.
    //pinMode(xshutPins[i], INPUT);
    io.digitalWrite(xshutPinsL0[i], HIGH);
    delay(10);

    sensorsL0[i].setTimeout(500);
    if (!sensorsL0[i].init())
    {
      Serial.print("Failed to detect and initialize sensor L0 ");
      Serial.println(i);
      while (1);
    }

    // Each sensor must have its address changed to a unique value other than
    // the default of 0x29 (except for the last one, which could be left at
    // the default). To make it simple, we'll just count up from 0x2A.
    sensorsL0[i].setAddress(VL53L0X_ADDRESS_START + i);

    sensorsL0[i].startContinuous(50);

    // VL53L1X_SetDistanceMode ();
  }


}

void PrintTofSerial(void) 
{
  for (uint8_t i = 0; i < sensorCountL0; i++)
  {
    Serial.print(Tofarray[i+4]);
    Serial.print('\t');
  }

  for (uint8_t i = 0; i < sensorCountL1; i++)
  {
    Serial.print(Tofarray[i]);
    Serial.print('\t');

  }
  
  Serial.println();
}

void updateTof(void)
{
  for (uint8_t i = 0; i < sensorCountL0; i++)
  {
    Tofarray[i+4] = sensorsL0[i].readRangeContinuousMillimeters(); 
    if (sensorsL0[i].timeoutOccurred()) { Serial.print(" L0 TIMEOUT"); }
  }

  for (uint8_t i = 0; i < sensorCountL1; i++)
  {
    Tofarray[i] = sensorsL1[i].read(false);
    if (sensorsL1[i].timeoutOccurred()) { Serial.print(" L1 TIMEOUT"); }
  }
  // Tofarray[0] = sensorsL1[0].read();  
  // Tofarray[1] = sensorsL1[1].read();  
  // Tofarray[2] = sensorsL1[2].read();  
  // Tofarray[3] = sensorsL1[3].read();  
  // Tofarray[4] = sensorsL0[0].readRangeContinuousMillimeters();  
  // Tofarray[5] = sensorsL0[1].readRangeContinuousMillimeters();
}

int TofcentreValue(void)
{
  return min(Tofarray[1], Tofarray[0]);
}

int TofLeftCentreValue (void) 
{
  return Tofarray[1];
}

int TofRightCentreValue (void)
{
  return Tofarray[0];
}

int TofleftValue (void) 
{
  return Tofarray[2];
}

int TofrightValue (void) 
{
  return Tofarray[3];
}

int TofbottomLeftValue (void)
{
  return Tofarray[5];
}

int TofbottomRightValue (void)
{
  return Tofarray[4];
}

void IMUsetup (void) 
{

  Serial.println("Orientation Sensor Test"); Serial.println("");

  /* Initialise the sensor */
  if (!bno.begin())
  {
    /* There was a problem detecting the BNO055 ... check your connections */
    Serial.print("Ooops, no BNO055 detected ... Check your wiring or I2C ADDR!");
    while (1);
  }

  delay(500);
}

void IMUloop(void)
{
  //could add VECTOR_ACCELEROMETER, VECTOR_MAGNETOMETER,VECTOR_GRAVITY...
  sensors_event_t orientationData; //, angVelocityData , linearAccelData, magnetometerData, accelerometerData, gravityData;
  bno.getEvent(&orientationData, Adafruit_BNO055::VECTOR_EULER);
  // bno.getEvent(&angVelocityData, Adafruit_BNO055::VECTOR_GYROSCOPE);
  // bno.getEvent(&linearAccelData, Adafruit_BNO055::VECTOR_LINEARACCEL);
  // bno.getEvent(&magnetometerData, Adafruit_BNO055::VECTOR_MAGNETOMETER);
  // bno.getEvent(&accelerometerData, Adafruit_BNO055::VECTOR_ACCELEROMETER);
  // bno.getEvent(&gravityData, Adafruit_BNO055::VECTOR_GRAVITY);

  g_headingDeg = orientationData.orientation.x;
  g_angleOfAttack = orientationData.orientation.pitch;
  // Serial.println(g_angleOfAttack);
  // Serial.println(g_headingDeg);

  // IMUprintEvent(&orientationData);
  // IMUprintEvent(&angVelocityData);
  // IMUprintEvent(&linearAccelData);
  // IMUprintEvent(&magnetometerData);
  // IMUprintEvent(&accelerometerData);
  // IMUprintEvent(&gravityData);

  // int8_t boardTemp = bno.getTemp();
  // Serial.println();
  // Serial.print(F("temperature: "));
  // Serial.println(boardTemp);

  // uint8_t system, gyro, accel, mag = 0;
  // bno.getCalibration(&system, &gyro, &accel, &mag);
  // Serial.println();
  // Serial.print("Calibration: Sys=");
  // Serial.print(system);
  // Serial.print(" Gyro=");
  // Serial.print(gyro);
  // Serial.print(" Accel=");
  // Serial.print(accel);
  // Serial.print(" Mag=");
  // Serial.println(mag);

  // Serial.println("--");
  // delay(BNO055_SAMPLERATE_DELAY_MS);
}

void IMUFastLoop(void)
{
  sensors_event_t linearAccelData;
  bno.getEvent(&linearAccelData, Adafruit_BNO055::VECTOR_LINEARACCEL);
  g_XAccel = linearAccelData.acceleration.x;
  // g_YAccel = linearAccelData.acceleration.y;

  if (abs(g_XAccel - g_XAccelPrev) > OBS_HIT_THRESHOLD) {
    g_hitflag = 1;
  }

  //Serial.println(g_XAccel);


}

uint8_t isHit(void)
{
  return(g_hitflag);
}

void ResetHitFalg(void)
{
  g_hitflag = 0;
}



void IMUprintEvent(sensors_event_t* event) {
  double x = -1000000, y = -1000000 , z = -1000000; //dumb values, easy to spot problem
  if (event->type == SENSOR_TYPE_ACCELEROMETER) {
    Serial.print("Accl:");
    x = event->acceleration.x;
    y = event->acceleration.y;
    z = event->acceleration.z;
  }
  else if (event->type == SENSOR_TYPE_ORIENTATION) {
    Serial.print("Orient:");
    x = event->orientation.x;
    y = event->orientation.y;
    z = event->orientation.z;
  }
  else if (event->type == SENSOR_TYPE_MAGNETIC_FIELD) {
    Serial.print("Mag:");
    x = event->magnetic.x;
    y = event->magnetic.y;
    z = event->magnetic.z;
  }
  else if (event->type == SENSOR_TYPE_GYROSCOPE) {
    Serial.print("Gyro:");
    x = event->gyro.x;
    y = event->gyro.y;
    z = event->gyro.z;
  }
  else if (event->type == SENSOR_TYPE_ROTATION_VECTOR) {
    Serial.print("Rot:");
    x = event->gyro.x;
    y = event->gyro.y;
    z = event->gyro.z;
  }
  else if (event->type == SENSOR_TYPE_LINEAR_ACCELERATION) {
    Serial.print("Linear:");
    x = event->acceleration.x;
    y = event->acceleration.y;
    z = event->acceleration.z;
  }
  else if (event->type == SENSOR_TYPE_GRAVITY) {
    Serial.print("Gravity:");
    x = event->acceleration.x;
    y = event->acceleration.y;
    z = event->acceleration.z;
  }
  else {
    Serial.print("Unk:");
  }
  Serial.print("\tx= ");
  Serial.print(x);
  Serial.print(" |\ty= ");
  Serial.print(y);
  Serial.print(" |\tz= ");
  Serial.println(z);
}

float GetHeadingDeg(void)
{
  return g_headingDeg;
}

float GetHeadingRad(void)
{
  return (g_headingDeg * PI / 180);
}

float GetAngleofAttack(void)
{
  return(g_angleOfAttack);
}

long microsecondsToMillimeters(long microseconds)
{
  return microseconds / 29 / 2 * 10;
} 

void UltrasoundSetup(void) 
{  
  pinMode(AtrigPin, OUTPUT);            //Setup ultrasound pins
  pinMode(AechoPin, INPUT);

  pinMode(BtrigPin, OUTPUT);            //Setup ultrasound pins
  pinMode(BechoPin, INPUT);
                   // initialize serial communication:
}

void UltrasoundLoop(void)
{
  long durationA, durationB;
  long Acm;
  long Bcm;
 
  // The sensor is triggered by a HIGH pulse of 10 or more microseconds.
  // Give a short LOW pulse beforehand to ensure a clean HIGH pulse:
  digitalWrite(AtrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(AtrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(AtrigPin, LOW);
 
  // Read the signal from the sensor: a HIGH pulse whose
  // duration is the time (in microseconds) from the sending
  // of the ping to the reception of its echo off of an object.
  durationA = pulseIn(AechoPin, HIGH); //, MAX_ULTRASOUND_DIST * 58);

  digitalWrite(BtrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(BtrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(BtrigPin, LOW);
  durationB = pulseIn(BechoPin, HIGH); //, MAX_ULTRASOUND_DIST * 58);
  
 
  // convert the time into a distance
  Acm = microsecondsToMillimeters(durationA);
  Bcm = microsecondsToMillimeters(durationB);
  if (Acm > MAX_ULTRASOUND_DIST) {
    Acm = MAX_ULTRASOUND_DIST;
  }
  if (Bcm > MAX_ULTRASOUND_DIST) {
    Bcm = MAX_ULTRASOUND_DIST;
  }

  filterData(&Acm, &Bcm);

  g_ultrsoundLeft = Acm;
  g_ultrasoundRight = Bcm;

  Serial.print(Acm);
  Serial.print('\t');
  Serial.print(Bcm);
  Serial.print('\t');
}
 
int GetUltrasoundLeft(void) {
  return g_ultrsoundLeft;
}

int GetUltrasoundRight(void) {
  return g_ultrasoundRight;
}

void filterData(long* acm , long* bcm)
{
  g_acmbuffer[write_index] = *acm;
  g_bcmbuffer[write_index] = *bcm;

  write_index++;
  if (write_index == BUFFER_SIZE){
    write_index = 0;
  }
  int acmSum = 0;
  int bcmSum = 0;
  for (size_t i = 0; i < BUFFER_SIZE; i++)
  {
    acmSum += g_acmbuffer[i];
    bcmSum += g_bcmbuffer[i];
  }

  *acm = (acmSum / BUFFER_SIZE);
  *bcm = (bcmSum / BUFFER_SIZE);
}

//for digital ir -- digital read on pin 21

void colourSetup(void)
{
  Serial.println("Color View Test!");

  if (tcs.begin(TCS34725_ADDRESS , &Wire1)) 
  {
    Serial.println("Found sensor");
  } else 
  {
    Serial.println("No TCS34725 found ... check your connections");
    while (1); // halt!
  }
}

void read_colour(void)
{
  uint16_t clear, red, green, blue;
  // Serial.println(g_angleOfAttack);


  tcs.setInterrupt(false);      // turn on LED

  delay(60);  // takes 50ms to read 
  
  tcs.getRawData(&red, &green, &blue, &clear);

  tcs.setInterrupt(true);  // turn off LED
  
  uint32_t sum = clear;
  float r, g, b;
  r = red; r /= sum;
  g = green; g /= sum;
  b = blue; b /= sum;
  r *= 256; g *= 256; b *= 256;
  
  g_currentcolour[0] = r; g_currentcolour[1] = g; g_currentcolour[2] = b;
  // Serial.print(g_currentcolour[0]);
  // Serial.print("\t");
  //   Serial.print(g_currentcolour[1]);
  // Serial.print("\t");
  //   Serial.print(g_currentcolour[2]);
  // Serial.println("");
}

int* getColour(void)
{
  return g_currentcolour;
}



void init_infrared(void)
{
  pinMode(infrared_pin, INPUT);
}

// Read infrared value
void read_infrared(void) 
{
  //IR sensor is inverted hence the ! not
  infrared_value = !digitalRead(infrared_pin);
  //Serial.print(infrared_value);
}

//Retrieve Inductive prox value
bool get_infrared(void)
{
  return infrared_value;
}

// Init Inductive Prox. Sensor
void init_inductive(void)
{
  pinMode(inductive_pin, INPUT);
}

// Read inductive value
void read_inductive(void) 
{
  //Inductive sensor is inverted hence the ! not
  inductive_value = !digitalRead(inductive_pin);
  //Serial.println(inductive_value);
}

//Retrieve Inductive prox value
bool get_inductive(void)
{
  return inductive_value;
}

