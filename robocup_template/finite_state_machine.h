/************************************
 *        finite_state_machine.h       *
 *************************************/

 /* This header is for functions and tasks for
  *  deciding which state the robot is in  */

#ifndef FINITE_STATE_MACHINE_H_
#define FINITE_STATE_MACHINE_H_


void runStateMachine(void);

void MoveForwardAvoid(void);

void CalcPos(void);

void CalcHome(void);


#endif /* FINITE_STATE_MACHINE_H_ */