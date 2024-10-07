
/********************************************************************************
 *                               ROBOCUP TEMPLATE                              
 *        
 *  
 *  This is a template program design with modules for 
 *  different components of the robot, and a task scheduler
 *  for controlling how frequently tasks sholud run
 *  
 *  
 *  written by: Logan Chatfield, Ben Fortune, Lachlan McKenzie, Jake Campbell
 *  
 ******************************************************************************/

//#include <Herkulex.h>             //smart servo
// #include <Adafruit_TCS34725.h>      //colour sensor
#include <Wire.h>                   //for I2C and SPI
#include <TaskScheduler.h>          //scheduler 

// Custom headers
#include "motors.h"
#include "sensors.h"
#include "weight_collection.h"
#include "return_to_base.h" 
#include "finite_state_machine.h"
#include "smartmove.h"

//**********************************************************************************
// Local Definitions
//**********************************************************************************

// Task period Definitions
// ALL OF THESE VALUES WILL NEED TO BE SET TO SOMETHING USEFUL !!!!!!!!!!!!!!!!!!!!
#define US_READ_TASK_PERIOD                 40
#define IR_READ_TASK_PERIOD                 100
#define INDUCTIVE_READ_TASK_PERIOD          100
#define COLOUR_READ_TASK_PERIOD             500
#define SENSOR_AVERAGE_PERIOD               40
#define SET_MOTOR_TASK_PERIOD               50
#define WEIGHT_SCAN_TASK_PERIOD             50
#define COLLECT_WEIGHT_TASK_PERIOD          40
#define RETURN_TO_BASE_TASK_PERIOD          40
#define DETECT_BASE_TASK_PERIOD             40
#define UNLOAD_WEIGHTS_TASK_PERIOD          40
#define CHECK_WATCHDOG_TASK_PERIOD          40
#define VICTORY_DANCE_TASK_PERIOD           40

#define PRINT_TOF_SERIAL_TASK_PERIOD        100
#define RUN_FINITE_STATE_TASK_PERIOD        50
#define PRINT_ENCODER_SERIAL_TASK_PERIOD    40
#define IMU_TASK_PERIOD                     40 
#define IMU_FAST_TASK_PERIOD                10
#define POS_TASK_PERIOD                     100
#define HOME_VECTOR_TASK_PERIOD             100
#define ODOMETRY_TASK_PERIOD                40
#define PRINT_ULTRASOUND_TASK_PERIOD        100
#define PRINT_WEIGHT_SCAN_TASK_PERIOD       100
#define UPDATE_TOF_TASK_PERIOD              50






// Task execution amount definitions
// -1 means indefinitely
#define US_READ_TASK_NUM_EXECUTE           -1
#define IR_READ_TASK_NUM_EXECUTE           -1
#define INDUCTIVE_READ_TASK_NUM_EXECUTE    -1
#define COLOUR_READ_TASK_NUM_EXECUTE       -1
#define SENSOR_AVERAGE_NUM_EXECUTE         -1
#define SET_MOTOR_TASK_NUM_EXECUTE         -1
#define WEIGHT_SCAN_TASK_NUM_EXECUTE       -1
#define COLLECT_WEIGHT_TASK_NUM_EXECUTE    -1
#define RETURN_TO_BASE_TASK_NUM_EXECUTE    -1
#define DETECT_BASE_TASK_NUM_EXECUTE       -1
#define UNLOAD_WEIGHTS_TASK_NUM_EXECUTE    -1
#define CHECK_WATCHDOG_TASK_NUM_EXECUTE    -1
#define VICTORY_DANCE_TASK_NUM_EXECUTE     -1

#define PRINT_TOF_SERIAL_NUM_EXECUTE       -1
#define RUN_FINITE_STATE_NUM_EXECUTE       -1
#define PRINT_ENCODER_SERIAL_NUM_EXECUTE   -1
#define IMU_NUM_EXECUTE                    -1
#define IMU_FAST_NUM_EXECUTE               -1
#define POS_NUM_EXECUTE                    -1
#define HOME_VECTOR_NUM_EXECUTE            -1
#define ODOMETRY_NUM_EXECUTE               -1
#define PRINT_ULTRASOUND_NUM_EXECUTE       -1
#define PRINT_WEIGHT_SCAN_NUM_EXECUTE      -1
#define UPDATE_TOF_NUM_EXECUTE             -1


// Pin deffinitions
#define IO_POWER  49



// Serial deffinitions
#define BAUD_RATE 115200 


//**********************************************************************************
// Function Definitions
//**********************************************************************************
void pin_init();
void robot_init();
void task_init();


//**********************************************************************************
// Task Scheduler and Tasks
//**********************************************************************************

/* The first value is the period, second is how many times it executes
   (-1 means indefinitely), third one is the callback function */

// Tasks for reading sensors 
// Task tRead_ultrasonic(US_READ_TASK_PERIOD,       US_READ_TASK_NUM_EXECUTE,        &read_ultrasonic);
Task tRead_infrared(IR_READ_TASK_PERIOD,         IR_READ_TASK_NUM_EXECUTE,        &read_infrared);
Task tRead_inductive(INDUCTIVE_READ_TASK_PERIOD,         INDUCTIVE_READ_TASK_NUM_EXECUTE,        &read_inductive);
Task tRead_colour(COLOUR_READ_TASK_PERIOD,       COLOUR_READ_TASK_NUM_EXECUTE,    &read_colour);
// Task tSensor_average(SENSOR_AVERAGE_PERIOD,      SENSOR_AVERAGE_NUM_EXECUTE,      &sensor_average);
Task tPrintTofserial(PRINT_TOF_SERIAL_TASK_PERIOD, PRINT_TOF_SERIAL_NUM_EXECUTE,  &PrintTofSerial);
Task tPrintEncoderSerial(PRINT_ENCODER_SERIAL_TASK_PERIOD, PRINT_ENCODER_SERIAL_NUM_EXECUTE, &printEncoderSerial);
Task tPrintUltrasound(PRINT_ULTRASOUND_TASK_PERIOD, PRINT_ULTRASOUND_NUM_EXECUTE, &UltrasoundLoop);

// Task to set the motor speeds and direction
Task tSet_motor(SET_MOTOR_TASK_PERIOD, SET_MOTOR_TASK_NUM_EXECUTE,  &set_motor);
Task tOdomReading(ODOMETRY_TASK_PERIOD, ODOMETRY_NUM_EXECUTE, &OdomReading);

// Tasks to scan for weights and collection upon detection
// Task tWeight_scan(WEIGHT_SCAN_TASK_PERIOD,       WEIGHT_SCAN_TASK_NUM_EXECUTE,    &weight_scan);
// Task tCollect_weight(COLLECT_WEIGHT_TASK_PERIOD, COLLECT_WEIGHT_TASK_NUM_EXECUTE, &collect_weight);

// Tasks to search for bases and unload weights
// Task tReturn_to_base(RETURN_TO_BASE_TASK_PERIOD, RETURN_TO_BASE_TASK_NUM_EXECUTE, &return_to_base);
// Task tDetect_base(DETECT_BASE_TASK_PERIOD,       DETECT_BASE_TASK_NUM_EXECUTE,    &detect_base);
// Task tUnload_weights(UNLOAD_WEIGHTS_TASK_PERIOD, UNLOAD_WEIGHTS_TASK_NUM_EXECUTE, &unload_weights);
Task tCalcPos(POS_TASK_PERIOD, POS_NUM_EXECUTE, &CalcPos);
Task tCalcHome(HOME_VECTOR_TASK_PERIOD, HOME_VECTOR_NUM_EXECUTE, &CalcHome);

// Tasks to check the 'watchdog' timer (These will need to be added in)
//Task tCheck_watchdog(CHECK_WATCHDOG_TASK_PERIOD, CHECK_WATCHDOG_TASK_NUM_EXECUTE, &check_watchdog);
//Task tVictory_dance(VICTORY_DANCE_TASK_PERIOD,   VICTORY_DANCE_TASK_NUM_EXECUTE,  &victory_dance);

Task trunStateMachine(RUN_FINITE_STATE_TASK_PERIOD, RUN_FINITE_STATE_NUM_EXECUTE, &runStateMachine);

Task tImuRefresh(IMU_TASK_PERIOD, IMU_NUM_EXECUTE, &IMUloop);
Task tImuFast(IMU_FAST_TASK_PERIOD, IMU_FAST_NUM_EXECUTE, &IMUFastLoop);
Task tWeightScan(PRINT_WEIGHT_SCAN_TASK_PERIOD, PRINT_WEIGHT_SCAN_NUM_EXECUTE, &weight_scan);
Task tUpdateTof(UPDATE_TOF_TASK_PERIOD, UPDATE_TOF_NUM_EXECUTE, &updateTof);



Scheduler taskManager;



//**********************************************************************************
// put your setup code here, to run once:
//**********************************************************************************
void setup() {
  Serial.begin(BAUD_RATE);
  pin_init();
  Wire.begin();
  motor_init();
  TofSensorInit();
  encoderSetUp();
  IMUsetup();
  task_init();
  robot_init();
  UltrasoundSetup();
  colourSetup();
  init_infrared();
  setHomeColour();
}

//**********************************************************************************
// Initialise the pins as inputs and outputs (otherwise, they won't work) 
// Set as high or low
//**********************************************************************************
void pin_init(){
    
    Serial.println("Pins have been initialised \n"); 

    pinMode(IO_POWER, OUTPUT);              //Pin 49 is used to enable IO power
    digitalWrite(IO_POWER, 1);              //Enable IO power on main CPU board
    pinMode(START_BUTTON, INPUT);
}

//**********************************************************************************
// Set default robot state
//**********************************************************************************
void robot_init() {
    Serial.println("Robot is ready \n");
}




//**********************************************************************************
// Initialise the tasks for the scheduler
//**********************************************************************************
void task_init() {  
  
  // This is a class/library function. Initialise the task scheduler
  taskManager.init();     
 
  // Add tasks to the scheduler
  // taskManager.addTask(tRead_ultrasonic);   //reading ultrasonic 
  taskManager.addTask(tRead_infrared);
  taskManager.addTask(tRead_inductive);
  taskManager.addTask(tRead_colour);
  // taskManager.addTask(tSensor_average);
  taskManager.addTask(tSet_motor); 
  // taskManager.addTask(tWeight_scan);
  // taskManager.addTask(tCollect_weight);
  // taskManager.addTask(tReturn_to_base);
  // taskManager.addTask(tDetect_base);
  // taskManager.addTask(tUnload_weights);
  //taskManager.addTask(tCheck_watchdog);
  //taskManager.addTask(tVictory_dance);  
  taskManager.addTask(tPrintTofserial);
  taskManager.addTask(trunStateMachine);
  taskManager.addTask(tPrintEncoderSerial);
  taskManager.addTask(tImuRefresh);
  taskManager.addTask(tImuFast);
  taskManager.addTask(tOdomReading);
  taskManager.addTask(tCalcPos);
  taskManager.addTask(tCalcHome);
  taskManager.addTask(tPrintUltrasound);
  taskManager.addTask(tWeightScan);
  taskManager.addTask(tUpdateTof);



  //enable the tasks
  // tRead_ultrasonic.enable();
  tRead_infrared.enable();
  tRead_inductive.enable();
  tRead_colour.enable();
  // tSensor_average.enable();
  tSet_motor.enable();
  // tWeight_scan.enable();
  // tCollect_weight.enable();
  // tReturn_to_base.enable();
  // tDetect_base.enable();
  // tUnload_weights.enable();
 //tCheck_watchdog.enable();
 //tVictory_dance.enable();
  // tPrintTofserial.enable();
  trunStateMachine.enable();
  // tPrintEncoderSerial.enable();
  tImuRefresh.enable();
  // tImuFast.enable();
  tOdomReading.enable();
  tCalcPos.enable();
  tCalcHome.enable();
  // tPrintUltrasound.enable();
  tWeightScan.enable();
  tUpdateTof.enable();


 Serial.println("Tasks have been initialised \n");
}



//**********************************************************************************
// put your main code here, to run repeatedly
//**********************************************************************************
void loop() {
  taskManager.execute();    //execute the scheduler
}
