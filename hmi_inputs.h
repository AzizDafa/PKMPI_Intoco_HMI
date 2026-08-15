// hmi_inputs.h
#ifndef HMI_INPUTS_H
#define HMI_INPUTS_H

#include <stdint.h>
#include <stdbool.h>

// External visibility for the state variables
extern volatile int32_t encoder_diff;
extern volatile bool enc_btn_pressed;
extern volatile bool pb_up_pressed;
extern volatile bool pb_down_pressed;

// Initialization function
void hmi_inputs_init(void);

#endif // HMI_INPUTS_H