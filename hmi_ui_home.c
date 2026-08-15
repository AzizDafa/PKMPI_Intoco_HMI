/* ========================================================================= */
/* hmi_ui_home.c                                                             */
/* ========================================================================= */
#include "hmi_ui_home.h"
#include "hmi_ui_menu.h"
#include "hmi_lvgl_input.h" 

lv_obj_t * btn_buka_menu = NULL;

static void btn_buka_menu_event_cb(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        hmi_menu_show_main();
    }
}

void hmi_ui_home_init(lv_obj_t * home_tile) {
    /* Setup Flexbox layout for the dashboard */
    lv_obj_set_flex_flow(home_tile, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(home_tile, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    /* Telemetry Labels */
    lv_obj_t * lbl_choc = lv_label_create(home_tile);
    lv_label_set_text(lbl_choc, "Suhu Cokelat: --- °C");
    lv_obj_set_style_text_font(lbl_choc, &lv_font_montserrat_20, 0);

    lv_obj_t * lbl_water = lv_label_create(home_tile);
    lv_label_set_text(lbl_water, "Suhu Air: --- °C");
    lv_obj_set_style_text_font(lbl_water, &lv_font_montserrat_20, 0);

    lv_obj_t * lbl_profile = lv_label_create(home_tile);
    lv_label_set_text(lbl_profile, "Profil: Belum Dipilih");
    lv_obj_set_style_text_font(lbl_profile, &lv_font_montserrat_20, 0);

    /* Main Menu Button */
    btn_buka_menu = lv_btn_create(home_tile);
    lv_obj_set_size(btn_buka_menu, 200, 50);
    
    lv_obj_t * lbl_btn = lv_label_create(btn_buka_menu);
    lv_label_set_text(lbl_btn, "Buka Menu");
    lv_obj_center(lbl_btn);

    lv_obj_add_event_cb(btn_buka_menu, btn_buka_menu_event_cb, LV_EVENT_CLICKED, NULL);

    /* Bind button to the unified encoder input group[cite: 1] */
    if (hmi_input_group != NULL) {
        lv_group_add_obj(hmi_input_group, btn_buka_menu);
    }
}