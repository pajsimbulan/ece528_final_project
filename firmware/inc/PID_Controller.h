/*
 * PID_Controller.h
 *
 */

#ifndef INC_PID_CONTROLLER_H_
#define INC_PID_CONTROLLER_H_

#include <stdint.h>

void Update_PID(uint8_t sensor_data, uint16_t nominal_pwm);
void Reset_PID(void);


#endif /* INC_PID_CONTROLLER_H_ */
