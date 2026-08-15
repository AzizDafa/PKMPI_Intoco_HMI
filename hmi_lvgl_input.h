/* hmi_lvgl_input.h */
#ifndef HMI_LVGL_INPUT_H
#define HMI_LVGL_INPUT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include <stdint.h>
#include "lvgl.h"

/* Global state variable for custom UI widgets to detect fine steps */
extern bool hmi_is_fine_step;

/* Global LVGL input group */
extern lv_group_t * hmi_input_group;

/**
 * @brief LVGL read callback for unified encoder and button inputs
 */
void hmi_encoder_read_cb(lv_indev_drv_t * indev_drv, lv_indev_data_t * data);

/**
 * @brief Initialize and register the LVGL unified encoder input device
 */
void hmi_lvgl_input_init(void);

#ifdef __cplusplus
}
#endif

#endif /* HMI_LVGL_INPUT_H */