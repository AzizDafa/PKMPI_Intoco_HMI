/* hmi_ui_scaffold.h */
#ifndef HMI_UI_SCAFFOLD_H
#define HMI_UI_SCAFFOLD_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

/* Structural Geometry Macros */
#define HMI_DISP_WIDTH       480
#define HMI_DISP_HEIGHT      320
#define HMI_STAT_BAR_HEIGHT  30
#define HMI_MAIN_AREA_HEIGHT (HMI_DISP_HEIGHT - HMI_STAT_BAR_HEIGHT)

/* 
 * Global label pointers exposed for UART telemetry parsing.
 * 
 * STRICT MEMORY RULE: NEVER use lv_label_set_text_fmt() for continuous 
 * telemetry updates. You MUST format your strings into a static char 
 * buffer on Core 1 and pass the static buffer via lv_label_set_text() 
 * to prevent LVGL heap fragmentation.
 */
extern lv_obj_t * lbl_status_target;
extern lv_obj_t * lbl_status_phase;
extern lv_obj_t * lbl_status_water;

/**
 * @brief Instantiates the static UI framework including the persistent 
 *        status bar and the main 3-pane tileview container.
 */
void hmi_ui_scaffold_init(void);

#ifdef __cplusplus
}
#endif

#endif /* HMI_UI_SCAFFOLD_H */