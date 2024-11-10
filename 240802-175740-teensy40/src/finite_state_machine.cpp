/************************************
 *        finite_state_machine.cpp       *
 * 
 * Finite state Machine for the Robot 
 * 
 * AUTHORS
 *         MARK DAY
 *         KIERAN JAMES
 *         JACK WILSON
 *************************************/


#include "finite_state_machine.h"
#include "weight_collection.h"
#include "return_to_base.h"
#include "sensors.h"
#include "motors.h"
#include "smartmove.h"
#include "Arduino.h"

enum states {
  START,
  HOME,
  SEARCHING,
  WEIGHTDETECTION,
  WAITFORIR,
  CHECKINDUCTIVE,
  TARGETCOLLECTION,
  DUMMYREJECTION,
  RETURNHOME,
  OPPONENTBASE,
  RAMP,
};

#define RUN_TIME 1000 * 80

enum states g_CurrentState = START;

int g_moved = 0;
int num_weights = 0;

bool flag_collection = false;
int firstOdom;

static unsigned long collection_watchdog = 0;
static unsigned long move_timer = 0;
static unsigned long Detectiontimer;

unsigned long new_time;

uint8_t g_playColourflag = 0;

u_int StartTime;

#define RAMPANGLE 6
#define RAMPTOFS  200

void runStateMachine(void) 
{
  if (millis() > (RUN_TIME + StartTime) && num_weights > 1 && g_CurrentState == SEARCHING) {
    g_CurrentState = RETURNHOME;
  } 
  if (num_weights == 3) {
    g_CurrentState = RETURNHOME;
    frontGateHalfClose();
  } 
  if (isHome() && g_CurrentState != START){
    g_CurrentState = HOME;
  }
  if (!g_playColourflag && GetDisHome() > 1000) {
    setPlayColour();
    g_playColourflag = 1;
  } 
  if (!isHome() && !isPlay() && GetDisHome() > 1000 && g_playColourflag && GetAngleofAttack() < 4) {
    g_CurrentState = OPPONENTBASE;
  }

  if (((GetAngleofAttack() > RAMPANGLE || ((TofbottomLeftValue() < RAMPTOFS) && (TofbottomRightValue() < RAMPTOFS))) && g_CurrentState != START) && GetDisHome() > 500){
    g_CurrentState = RAMP;
  }

  // Serial.println(digitalRead(START_BUTTON));
  Serial.println(g_CurrentState);
  switch (g_CurrentState) {
    case START:
      // Serial.println("Start State \n");
      frontGateCentre();
      BackGateClose();
      if (digitalRead(START_BUTTON)) {
        StartTime = millis();
        g_CurrentState = SEARCHING;
      }
      break;

    case SEARCHING:
      MoveForwardAvoid(10);
      if (get_infrared()) {
        g_CurrentState = CHECKINDUCTIVE;
      }
      if (GetWeightDetectionLeft() || GetWeightDetectionRight() || GetWeightDetectionCenter()) {
        g_CurrentState = WEIGHTDETECTION;
        Detectiontimer = millis();
      } 
      frontGateCentre();
      BackGateClose();
      break;


    case WEIGHTDETECTION:
      if (millis() > Detectiontimer + 7000) {
        Serial.print("Weight Detect timeout");
        g_CurrentState = RAMP;
        return;
        break;
      }

      if (GetWeightDetectionLeft()) {
        Serial.println("left");
        if (TofbottomLeftValue() < 200){
          //Turns Left for 500ms at speed 7 then stops turning
          TurnLeftForTime(6, 100);
          // TurnLeft(7);
          collection_watchdog = millis() + 5000;
          g_CurrentState = WAITFORIR;
        } else if (TofbottomLeftValue() < 400) {
          Serial.println("longturnleft");
          TurnLeftForTime(6, 50);
        }
        MoveForwardAvoid(7);
      } else if (GetWeightDetectionRight()) {
        Serial.println("right");
        if (TofbottomRightValue() < 200){
          //Turns Right for 500ms at speed 7 then stops turning
          TurnRightForTime(6, 100);
          // TurnRight(7);
          collection_watchdog = millis() + 5000;
          g_CurrentState = WAITFORIR;
        } else if (TofbottomRightValue() < 400) {
          Serial.println("longturnright");
          TurnRightForTime(6, 50);
        }
        MoveForwardAvoid(7);
      } else if (GetWeightDetectionCenter()) {
        Serial.println("centre");
        MoveForwardAvoid(7);
        if ((TofbottomLeftValue() + TofbottomRightValue())/2 < 300) {
          Serial.println("DRIVE IN");
          collection_watchdog = millis() + 5000;
          g_CurrentState = WAITFORIR;
        }
        
      } else {
        g_CurrentState = SEARCHING;
      }
      break;


    case WAITFORIR:
      
      if (!get_infrared()) {
        //unsigned long funcTimer = millis();
        MoveForwardAvoid(7);
        if (millis() > collection_watchdog) {
          Serial.print("Wait IR timeout");
          MoveBackward(10);
          set_motor();
          delay(400);

          TurnLeftForTime(10, 900);
          g_CurrentState = SEARCHING;
          return;
        }
      } else {
        Serial.println("IR DETECTION");
        delay(50);
        MoveForward(0);
        g_CurrentState = CHECKINDUCTIVE;
      }
      break;
    case CHECKINDUCTIVE:
      delay(100);
      read_inductive();
      move_timer = millis();

      if (get_inductive())
      {
        g_CurrentState = TARGETCOLLECTION;
        Serial.println("Target!");
      }
      else
      {
        g_CurrentState = DUMMYREJECTION;
        Serial.println("Dummy!");
      }
      
      break;

    case TARGETCOLLECTION:
      new_time = millis();
      
      //Sequence is written in reverse order
      if (new_time  > move_timer + 2050) {          //FOURTH  Wait 300ms
        frontGateCentre();
        Serial.println("40");
        num_weights += 1;
        g_CurrentState = SEARCHING;
      } else if (new_time  > move_timer + 1050) {   //THIRD   Wait 500ms
        MoveForward(0);
        frontGateClose();
        Serial.println("30");
      } else if (new_time  > move_timer + 550) {   //SECOND  Wait 200ms
        MoveForward(7);
        Serial.println("20");
      } else if (new_time  > move_timer + 50) {    //FIRST   Wait 50ms
        frontGateHalfOpen();
        Serial.println("10");
      }

      break;

    case DUMMYREJECTION:
      new_time = millis();
      
      //Sequence is written in reverse order so the tasks occur once
      if (new_time  > move_timer + 2550) {          //FOURTH  Wait 300ms
        frontGateCentre();
        g_CurrentState = SEARCHING;
      } else if (new_time  > move_timer + 1550) {   //THIRD   Wait 500ms
        MoveForward(0);
        frontGateOpen();
      } else if (new_time > move_timer + 550) {   //SECOND  Wait 200ms
        MoveForward(7);
      } else if (new_time > move_timer + 50) {    //FIRST   Wait 50ms
        frontGateHalfClose();
      }

      break;

    case RETURNHOME:
      if (isHome()){
        g_CurrentState = HOME;

        MoveForward(0);
        // g_moved = 0;
      } else {
        Serial.println("Going Home");
        MoveTo(0,0,10);
        frontGateHalfClose();
        // if (get_infrared() && num_weights < 3) {
        //   g_CurrentState = CHECKINDUCTIVE;
        // }
        // if ((GetWeightDetectionLeft() || GetWeightDetectionRight() || GetWeightDetectionCenter()) && num_weights < 3) {
        //   g_CurrentState = WEIGHTDETECTION;
        //   Detectiontimer = millis();
        // } 
      }
      break;

    case HOME:
      // do home stuff 
      if (num_weights != 0 && millis() > (RUN_TIME + StartTime)) {
        // float heading = GetHeadingDeg();
        // float target_heading = fmod(heading + 180, 360.0);  // Normalize to [0, 360)
        // SetHeadingDeg(target_heading);
        
        // MOVE FORWARD INTO BASE AND TURN
        MoveForward(10);
        set_motor();
        delay(1000);
        TurnLeftForTime(10, 1600);
        BackGateOpen();
        set_motor();
        delay(200);
        frontGateClose();
        // MoveForward(10);
        // set_motor();
        // delay(200);
        // resetHomePos();

        for (size_t i = 0; i < 10; i++)
        {
          MoveBackward(2);
          set_motor();
          delay(300);
          
          MoveBackward(4);
          set_motor();
          delay(100);
          
          MoveBackward(6);
          set_motor();
          delay(100);
          
          MoveBackward(8);
          set_motor();
          delay(100);

          MoveBackward(10);
          set_motor();
          delay(400);

          MoveForward(10);
          set_motor();
          delay(300);

          MoveForward(8);
          set_motor();
          delay(100);

          MoveForward(6);
          set_motor();
          delay(100);

          MoveForward(4);
          set_motor();
          delay(100);

          MoveForward(2);
          set_motor();
          delay(300);

          MoveForward(0);
          set_motor();
          delay(100);
          // if (i%2 == 0) {
          //   TurnLeftForTime(7, 200);
          // } else {
          //   TurnRightForTime(7, 200);
          // }
          TurnLeftForTime(7, 100);
        }
        

        num_weights = 0;
        g_CurrentState = SEARCHING;
        MoveForward(0);
      } else {
        g_CurrentState = SEARCHING;
        MoveForwardAvoid(10);
      }
    break;

    case OPPONENTBASE:
      // back up 
      MoveBackward(10);
      set_motor();
      delay(500);
      // turn into free space
      if (TofleftValue() > TofrightValue()){
        TurnLeftForTime(10, 1000);
      } else {
        TurnRightForTime(10, 1000);
      }
      g_CurrentState = SEARCHING;
    break;

    case RAMP:
      // back up 
      MoveBackward(10);
      set_motor();
      delay(500);
      // turn into free space
      if (TofleftValue() > TofrightValue()){
        TurnLeftForTime(10, 1000);
      } else {
        TurnRightForTime(10, 1000);
      }
      g_CurrentState = SEARCHING;
    break;


  }
}