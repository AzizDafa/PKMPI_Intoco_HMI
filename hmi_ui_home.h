/* ========================================================================= */
/* hmi_ui_home.h                                                             */
/* ========================================================================= */
#ifndef HMI_UI_HOME_H
#define HMI_UI_HOME_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

/* Expose the home button globally so the menu engine can restore focus */
extern lv_obj_t * btn_buka_menu;

/**
 * @brief Initializes the telemetry dashboard on the home tile.
 * @param home_tile The parent container (tile) for the dashboard.
 */
void hmi_ui_home_init(lv_obj_t * home_tile);

#ifdef __cplusplus
}
#endif

#endif /* HMI_UI_HOME_H */