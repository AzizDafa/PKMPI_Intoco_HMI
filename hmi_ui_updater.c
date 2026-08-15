/* hmi_ui_updater.c */
#include "hmi_ui_updater.h"
#include "hmi_telemetry.h"
#include "hmi_ui_scaffold.h"
#include "lvgl.h"
#include <stdio.h>

static void hmi_ui_update_timer_cb(lv_timer_t * timer) {
    (void)timer; 
    
    hmi_telemetry_t snapshot;
    
    if (!hmi_telemetry_get_snapshot(&snapshot)) {
        return; 
    }

    static char buf_target[32];
    static char buf_water[32];
    static char buf_phase[32];

    snprintf(buf_target, sizeof(buf_target), "T: %.1f °C", snapshot.choc_temp);
    lv_label_set_text(lbl_status_target, buf_target);

    snprintf(buf_water, sizeof(buf_water), "W: %.1f °C", snapshot.water_temp);
    lv_label_set_text(lbl_status_water, buf_water);

    const char * phase_str;
    switch (snapshot.phase) {
        case 0:  
            phase_str = "IDLE"; 
            break;
        case 1:  
            phase_str = "MELT"; 
            break;
        case 2:  
            phase_str = "COOL"; 
            break;
        case 3:  
            phase_str = "TEMPER"; 
            break;
        case 4:  
            phase_str = "HOLD"; 
            break;
        default: 
            phase_str = "ERR"; 
            break;
    }

    snprintf(buf_phase, sizeof(buf_phase), "Phase: %s", phase_str);
    lv_label_set_text(lbl_status_phase, buf_phase);
}

void hmi_ui_updater_init(void) {
    lv_timer_create(hmi_ui_update_timer_cb, 250, NULL);
}