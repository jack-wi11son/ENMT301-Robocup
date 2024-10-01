//************************************
//         return_to_base.h    
//************************************


#ifndef RETURN_TO_BASE_H_
#define RETURN_TO_BASE_H_

#include <stdint.h>

// Return to home base
void return_to_base();

// Detect what base (if any) the robot is above
void detect_base();

// Unload weights in home base
void unload_weights();

void CalcHome(void);

int32_t GetDisHome(void);

void setHomeColour(void);

int isHome(void);


#endif /* RETURN_TO_BASE_H_ */