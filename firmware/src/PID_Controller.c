/*
 * PID_Controller.c
 *
 */
#include "../inc/PID_Controller.h"
#include "../inc/Motor.h"
#include <stdbool.h>

#define PID_KP 225.0f
#define PID_KI 5.0f
#define PID_KD 0.3f
#define PID_SAMPLE_SECONDS 0.002f
#define PID_D_FILTER_ALPHA 0.20f
#define PID_INTEGRAL_LIMIT 30.0f
#define PID_PWM_LIMIT 1200
#define SENSOR_STEERING_SIGN 1

float PID_Integral = 0.0f;
float PID_Previous_Error = 0.0f;
float PID_Filtered_Slope = 0.0f;
bool PID_Has_Previous = false;

/**
 * @brief Estimate a signed line error from a nonzero sensor mask
 */
float Line_Error(uint8_t sensor_data) {
    const int8_t weights[8] = {7,5,3,1,-1,-3,-5,-7};
    int16_t sum = 0;
    uint8_t active = 0U;
    uint8_t bit;
    for(bit = 0U; bit < 8U; bit++) {
        if (sensor_data & (1U << bit)) {
            sum += weights[bit];
            active++;
        }
    }
    return SENSOR_STEERING_SIGN * (float)sum / active;
}

/**
 * @brief limit a value to the range from -limit to +limit
 */
float Clamp_Signed(float value, float limit) {
    if(value > limit) return limit;
    if (value < -limit) return -limit;
    return value;
}

/**
 * @brief Clear the steering history before a new run
 */
void Reset_PID(void) {
    PID_Integral = 0.0f;
    PID_Previous_Error = 0.0f;
    PID_Filtered_Slope = 0.0f;
    PID_Has_Previous = false;
}

void Update_PID(uint8_t sensor_data, uint16_t nominal_pwm) {
    float error = Line_Error(sensor_data);

    //P
    float proportional = PID_KP * error;

    //D
    //Use zero slope on the first reading in a run
    float slope = 0.0f;
    if(PID_Has_Previous) slope = (error - PID_Previous_Error) / PID_SAMPLE_SECONDS;
    PID_Previous_Error = error;
    PID_Has_Previous = true;
    PID_Filtered_Slope += PID_D_FILTER_ALPHA * (slope - PID_Filtered_Slope);
    float derivative = PID_KD * PID_Filtered_Slope;

    //I
    //accumulate error only when it can help the output
    float next_integral = Clamp_Signed(PID_Integral + (error * PID_SAMPLE_SECONDS), PID_INTEGRAL_LIMIT);
    float next_output = proportional + PID_KI * next_integral + derivative;

    if((next_output <= PID_PWM_LIMIT || error <0.0f) &&
       (next_output >= -PID_PWM_LIMIT || error>0.0f)) {
        PID_Integral = next_integral;
    }

    //PID: P + I + D
    float output = proportional + PID_KI * PID_Integral + derivative;


    //PID -> Wheel command
    //a positive correction increases the left PWM and decreases the right
    int16_t correction = (int16_t)Clamp_Signed(output, PID_PWM_LIMIT);
    Motor_Forward((uint16_t)(nominal_pwm + correction), (uint16_t)(nominal_pwm-correction));


}


