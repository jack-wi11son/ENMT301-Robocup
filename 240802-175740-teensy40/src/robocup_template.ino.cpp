# 1 "C:\\Users\\msd60\\AppData\\Local\\Temp\\tmpoeqfjl_z"
#include <Arduino.h>
# 1 "//file/Usersm$/msd60/Home/My Documents/PlatformIO/Projects/240802-175740-teensy40/src/robocup_template.ino"
# 17 "//file/Usersm$/msd60/Home/My Documents/PlatformIO/Projects/240802-175740-teensy40/src/robocup_template.ino"
#include <Wire.h>
#include <TaskScheduler.h>


#include "motors.h"
#include "sensors.h"

#include "return_to_base.h"
#include "finite_state_machine.h"
#include "smartmove.h"







#define US_READ_TASK_PERIOD 40
#define IR_READ_TASK_PERIOD 40
#define COLOUR_READ_TASK_PERIOD 40
#define SENSOR_AVERAGE_PERIOD 40
#define SET_MOTOR_TASK_PERIOD 50
#define WEIGHT_SCAN_TASK_PERIOD 40
#define COLLECT_WEIGHT_TASK_PERIOD 40
#define RETURN_TO_BASE_TASK_PERIOD 40
#define DETECT_BASE_TASK_PERIOD 40
#define UNLOAD_WEIGHTS_TASK_PERIOD 40
#define CHECK_WATCHDOG_TASK_PERIOD 40
#define VICTORY_DANCE_TASK_PERIOD 40

#define PRINT_TOF_SERIAL_TASK_PERIOD 80
#define RUN_FINITE_STATE_TASK_PERIOD 40
#define PRINT_ENCODER_SERIAL_TASK_PERIOD 40
#define IMU_TASK_PERIOD 40
#define POS_TASK_PERIOD 100
#define HOME_VECTOR_TASK_PERIOD 100
#define ODOMETRY_TASK_PERIOD 40







#define US_READ_TASK_NUM_EXECUTE -1
#define IR_READ_TASK_NUM_EXECUTE -1
#define COLOUR_READ_TASK_NUM_EXECUTE -1
#define SENSOR_AVERAGE_NUM_EXECUTE -1
#define SET_MOTOR_TASK_NUM_EXECUTE -1
#define WEIGHT_SCAN_TASK_NUM_EXECUTE -1
#define COLLECT_WEIGHT_TASK_NUM_EXECUTE -1
#define RETURN_TO_BASE_TASK_NUM_EXECUTE -1
#define DETECT_BASE_TASK_NUM_EXECUTE -1
#define UNLOAD_WEIGHTS_TASK_NUM_EXECUTE -1
#define CHECK_WATCHDOG_TASK_NUM_EXECUTE -1
#define VICTORY_DANCE_TASK_NUM_EXECUTE -1

#define PRINT_TOF_SERIAL_NUM_EXECUTE -1
#define RUN_FINITE_STATE_NUM_EXECUTE -1
#define PRINT_ENCODER_SERIAL_NUM_EXECUTE -1
#define IMU_NUM_EXECUTE -1
#define POS_NUM_EXECUTE -1
#define HOME_VECTOR_NUM_EXECUTE -1
#define ODOMETRY_NUM_EXECUTE -1



#define IO_POWER 49



#define BAUD_RATE 115200
# 104 "//file/Usersm$/msd60/Home/My Documents/PlatformIO/Projects/240802-175740-teensy40/src/robocup_template.ino"
Task tPrintTofserial(PRINT_TOF_SERIAL_TASK_PERIOD, PRINT_TOF_SERIAL_NUM_EXECUTE, &PrintTofSerial);
Task tPrintEncoderSerial(PRINT_ENCODER_SERIAL_TASK_PERIOD, PRINT_ENCODER_SERIAL_NUM_EXECUTE, &printEncoderSerial);


Task tSet_motor(SET_MOTOR_TASK_PERIOD, SET_MOTOR_TASK_NUM_EXECUTE, &set_motor);
Task tOdomReading(ODOMETRY_TASK_PERIOD, ODOMETRY_NUM_EXECUTE, &OdomReading);
# 119 "//file/Usersm$/msd60/Home/My Documents/PlatformIO/Projects/240802-175740-teensy40/src/robocup_template.ino"
Task tCalcPos(POS_TASK_PERIOD, POS_NUM_EXECUTE, &CalcPos);
Task tCalcHome(HOME_VECTOR_TASK_PERIOD, HOME_VECTOR_NUM_EXECUTE, &CalcHome);





Task trunStateMachine(RUN_FINITE_STATE_TASK_PERIOD, RUN_FINITE_STATE_NUM_EXECUTE, &runStateMachine);

Task tImuRefresh(IMU_TASK_PERIOD, IMU_NUM_EXECUTE, &IMUloop);



Scheduler taskManager;




void pin_init();
void robot_init();
void task_init();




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

}





void pin_init(){

    Serial.println("Pins have been initialised \n");

    pinMode(IO_POWER, OUTPUT);
    digitalWrite(IO_POWER, 1);
}




void robot_init() {
    Serial.println("Robot is ready \n");
}




void task_init() {


  taskManager.init();






  taskManager.addTask(tSet_motor);







  taskManager.addTask(tPrintTofserial);
  taskManager.addTask(trunStateMachine);
  taskManager.addTask(tPrintEncoderSerial);
  taskManager.addTask(tImuRefresh);
  taskManager.addTask(tOdomReading);
  taskManager.addTask(tCalcPos);
  taskManager.addTask(tCalcHome);
# 212 "//file/Usersm$/msd60/Home/My Documents/PlatformIO/Projects/240802-175740-teensy40/src/robocup_template.ino"
  tSet_motor.enable();







  tPrintTofserial.enable();
  trunStateMachine.enable();
  tPrintEncoderSerial.enable();
  tImuRefresh.enable();
  tOdomReading.enable();
  tCalcPos.enable();
  tCalcHome.enable();

 Serial.println("Tasks have been initialised \n");
}






void loop() {
  taskManager.execute();
}
