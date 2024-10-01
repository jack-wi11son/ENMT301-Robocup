//************************************
//         motors.h    
//************************************

#ifndef MOTORS_H_
#define MOTORS_H_

#include "stdint.h"
#include <Servo.h>

// SET THIS TO REAL VALUES
#define LEFT_MOTOR_ADDRESS 0      //Pin corresponding to the left dc motor
#define RIGHT_MOTOR_ADDRESS 1     //Pin corresponding to the right dc motor
#define LEFT_COMBINE_MOTOR_ADDRESS 28   //Pin corresponding to the left combine dc motor
#define RIGHT_COMBINE_MOTOR_ADDRESS 29
#define MIN_SPEED_CAP 1050           //Set the minimum speed value that can be written to the motors
#define MAX_SPEED_CAP 1950           //Set the maximum speed value that can be written to the motors


void motor_init(void);

uint16_t check_speed_limits(uint16_t speed);

void set_motor(void);

void MoveForward(uint8_t speed);

void MoveBackward(uint8_t speed);

void TurnLeft(uint8_t speed);

void TurnRight(uint8_t speed);

void TurnLeftForTime(uint8_t speed, unsigned long duration);

void TurnRightForTime(uint8_t speed, unsigned long duration);

void SetHeadingDeg(float target_heading);

void RunCombineMotors(uint8_t speed);

void encoderSetUp(void);

void printEncoderSerial(void);

void doEncoder1A(void);

void doEncoder2A(void);

void OdomReading(void);

float GetOdom(void);

int getFrontGatePOS(void);

void frontGateCentre(void);

void frontGateOpen(void);

void frontGateClose(void);

void frontGateHalfOpen(void);

void frontGateHalfClose(void);

int getBackGatePOS(void);

void BackGateOpen(void);

void BackGateClose(void);

#endif /* MOTORS_H_ */
