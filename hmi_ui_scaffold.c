/* hmi_ui_scaffold.c */
#include <stddef.h> /* Added: Explicit definition for NULL */
#include "hmi_ui_scaffold.h"
#include "hmi_lvgl_input.h" 

/* Allocate memory for the externalized global widget pointers */
lv_obj_t * lbl_status_target = NULL;
lv_obj_t * lbl_status_phase  = NULL;
lv_obj_t * lbl_status_water  = NULL;

void hmi_ui_scaffold_init(void) {
    /* Fetch the currently active LVGL screen */
    lv_obj_t * scr = lv_scr_act();
    
    /* ==========================================================
     * 1. PERSISTENT STATUS BAR (TOP)
     * ========================================================== */
    lv_obj_t * status_bar = lv_obj_create(scr);
    lv_obj_set_size(status_bar, HMI_DISP_WIDTH, HMI_STAT_BAR_HEIGHT);
    lv_obj_align(status_bar, LV_ALIGN_TOP_MID, 0, 0);
    
    /* Strict styling: Disable scrolling, remove heavy borders/padding */
    lv_obj_clear_flag(status_bar, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_pad_all(status_bar, 5, LV_PART_MAIN);
    lv_obj_set_style_radius(status_bar, 0, LV_PART_MAIN);
    lv_obj_set_style_border_width(status_bar, 1, LV_PART_MAIN);
    lv_obj_set_style_border_side(status_bar, LV_BORDER_SIDE_BOTTOM, LV_PART_MAIN);

    /* Left Element: Target Temperature */
    lbl_status_target = lv_label_create(status_bar);
    lv_label_set_text(lbl_status_target, "Target: --- °C");
    lv_obj_align(lbl_status_target, LV_ALIGN_LEFT_MID, 0, 0);
    
    /* Center Element: Phase */
    lbl_status_phase = lv_label_create(status_bar);
    lv_label_set_text(lbl_status_phase, "Phase: IDLE");
    lv_obj_align(lbl_status_phase, LV_ALIGN_CENTER, 0, 0);
    
    /* Right Element: Water Temperature */
    lbl_status_water = lv_label_create(status_bar);
    lv_label_set_text(lbl_status_water, "Water: --- °C");
    lv_obj_align(lbl_status_water, LV_ALIGN_RIGHT_MID, 0, 0);

    /* ==========================================================
     * 2. TILEVIEW SCAFFOLDING (BOTTOM)
     * ========================================================== */
    /* Created on the main screen to prevent scroll overlap with status bar */
    lv_obj_t * tv_main = lv_tileview_create(scr);
    
    /* Occupy strictly the remaining screen area */
    lv_obj_set_size(tv_main, HMI_DISP_WIDTH, HMI_MAIN_AREA_HEIGHT);
    lv_obj_set_pos(tv_main, 0, HMI_STAT_BAR_HEIGHT);
    lv_obj_set_scrollbar_mode(tv_main, LV_SCROLLBAR_MODE_OFF);

    /* --- Tile 0,0: HOME --- */
    lv_obj_t * tile_home = lv_tileview_add_tile(tv_main, 0, 0, LV_DIR_HOR);
    lv_obj_t * lbl_home = lv_label_create(tile_home);
    lv_label_set_text(lbl_home, "HOME: Active Temps");
    lv_obj_align(lbl_home, LV_ALIGN_CENTER, 0, 0);

    /* --- Tile 1,0: GRAFIK --- */
    lv_obj_t * tile_grafik = lv_tileview_add_tile(tv_main, 1, 0, LV_DIR_HOR);
    lv_obj_t * lbl_grafik = lv_label_create(tile_grafik);
    lv_label_set_text(lbl_grafik, "GRAFIK: PID Curves");
    lv_obj_align(lbl_grafik, LV_ALIGN_CENTER, 0, 0);

    /* --- Tile 2,0: RIWAYAT --- */
    lv_obj_t * tile_riwayat = lv_tileview_add_tile(tv_main, 2, 0, LV_DIR_HOR);
    lv_obj_t * lbl_riwayat = lv_label_create(tile_riwayat);
    lv_label_set_text(lbl_riwayat, "RIWAYAT: System Logs");
    lv_obj_align(lbl_riwayat, LV_ALIGN_CENTER, 0, 0);

    /* ==========================================================
     * 3. HARDWARE INPUT BINDING
     * ========================================================== */
    /* Register the main tileview to the unified input encoder group */
    if (hmi_input_group != NULL) {
        lv_group_add_obj(hmi_input_group, tv_main);
    }
}