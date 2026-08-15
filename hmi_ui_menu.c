/* ========================================================================= */
/* hmi_ui_menu.c                                                             */
/* ========================================================================= */
#include "hmi_ui_menu.h" 
#include "hmi_ui_home.h" 
#include "hmi_lvgl_input.h" 
#include <stdio.h>
#include <string.h>

static lv_obj_t * main_menu_list = NULL; 
static lv_obj_t * choc_list = NULL;
static lv_obj_t * konfirmasi_cont = NULL;
static lv_obj_t * setelan_list = NULL;
static lv_obj_t * performa_list = NULL;
static lv_obj_t * editor_cont = NULL;

static const choc_profile_t mock_chocs[] = {
    {"Cokelat Hitam", 45.0f, 27.0f, 31.0f, 120, 120, 120, 34.0f},
    {"Cokelat Susu", 45.0f, 27.0f, 29.0f, 120, 120, 120, 33.0f},
    {"Cokelat Putih", 45.0f, 26.0f, 28.0f, 120, 120, 120, 32.0f}
};

/* Forward declarations */
static void btn_back_to_main_event_cb(lv_event_t * e);
static void btn_choc_select_cb(lv_event_t * e);
static void btn_konfirmasi_back_cb(lv_event_t * e);
static void btn_konfirmasi_start_cb(lv_event_t * e);

static void btn_back_event_cb(lv_event_t * e) { 
    lv_event_code_t code = lv_event_get_code(e); 
    if (code == LV_EVENT_CLICKED) { 
        if (main_menu_list != NULL) { 
            lv_obj_del(main_menu_list); 
            main_menu_list = NULL; 
        } 
        
        if (hmi_input_group != NULL) { 
            lv_group_remove_all_objs(hmi_input_group); 
            if (btn_buka_menu != NULL) { 
                lv_group_add_obj(hmi_input_group, btn_buka_menu); 
            } 
        } 
    } 
} 

static void btn_mode_select_cb(lv_event_t * e) {
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        uint8_t mode = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
        if (main_menu_list != NULL) {
            lv_obj_del(main_menu_list);
            main_menu_list = NULL;
        }
        hmi_menu_show_choc_list(mode);
    }
}

static void btn_setelan_select_cb(lv_event_t * e) {
    if (main_menu_list != NULL) {
        lv_obj_del(main_menu_list);
        main_menu_list = NULL;
    }
    hmi_menu_show_setelan();
}

void hmi_menu_show_main(void) { 
    if (hmi_input_group != NULL) { 
        lv_group_remove_all_objs(hmi_input_group); 
    } 

    main_menu_list = lv_list_create(lv_scr_act()); 
    lv_obj_set_size(main_menu_list, 480, 290); 
    lv_obj_set_pos(main_menu_list, 0, 30); 
    
    lv_obj_t * btn_temper = lv_list_add_btn(main_menu_list, NULL, "Temper"); 
    lv_obj_add_event_cb(btn_temper, btn_mode_select_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)MODE_TEMPER);
    
    lv_obj_t * btn_preheat = lv_list_add_btn(main_menu_list, NULL, "Preheat"); 
    lv_obj_add_event_cb(btn_preheat, btn_mode_select_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)MODE_PREHEAT);
    
    lv_obj_t * btn_setelan = lv_list_add_btn(main_menu_list, NULL, "Setelan"); 
    lv_obj_add_event_cb(btn_setelan, btn_setelan_select_cb, LV_EVENT_CLICKED, NULL);
    
    lv_list_add_btn(main_menu_list, NULL, "Kendali Manual"); 
    lv_list_add_btn(main_menu_list, NULL, "Hentikan Proses Tempering"); 
    lv_list_add_btn(main_menu_list, NULL, "Troubleshoot"); 
    lv_list_add_btn(main_menu_list, NULL, "Tentang"); 
    
    lv_obj_t * btn_back = lv_list_add_btn(main_menu_list, NULL, "Kembali ke Home"); 
    lv_obj_add_event_cb(btn_back, btn_back_event_cb, LV_EVENT_CLICKED, NULL); 

    if (hmi_input_group != NULL) { 
        lv_group_add_obj(hmi_input_group, main_menu_list); 
    } 
} 

static void btn_setelan_to_choc_cb(lv_event_t * e) {
    if (setelan_list != NULL) {
        lv_obj_del(setelan_list);
        setelan_list = NULL;
    }
    hmi_menu_show_choc_list(MODE_EDIT_CHOC);
}

static void btn_setelan_to_performa_cb(lv_event_t * e) {
    if (setelan_list != NULL) {
        lv_obj_del(setelan_list);
        setelan_list = NULL;
    }
    hmi_menu_show_performa();
}

static void btn_setelan_back_cb(lv_event_t * e) {
    if (setelan_list != NULL) {
        lv_obj_del(setelan_list);
        setelan_list = NULL;
    }
    hmi_menu_show_main();
}

void hmi_menu_show_setelan(void) {
    if (hmi_input_group != NULL) {
        lv_group_remove_all_objs(hmi_input_group);
    }

    setelan_list = lv_list_create(lv_scr_act());
    lv_obj_set_size(setelan_list, 480, 290);
    lv_obj_set_pos(setelan_list, 0, 30);

    lv_obj_t * btn_param = lv_list_add_btn(setelan_list, NULL, "Parameter temper");
    lv_obj_add_event_cb(btn_param, btn_setelan_to_choc_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * btn_perf = lv_list_add_btn(setelan_list, NULL, "Performa");
    lv_obj_add_event_cb(btn_perf, btn_setelan_to_performa_cb, LV_EVENT_CLICKED, NULL);

    lv_list_add_btn(setelan_list, NULL, "Kecerahan Layar");
    lv_list_add_btn(setelan_list, NULL, "Layar Sentuh");
    lv_list_add_btn(setelan_list, NULL, "Peredupan Otomatis");

    lv_obj_t * btn_back = lv_list_add_btn(setelan_list, NULL, "Kembali");
    lv_obj_add_event_cb(btn_back, btn_setelan_back_cb, LV_EVENT_CLICKED, NULL);

    if (hmi_input_group != NULL) {
        lv_group_add_obj(hmi_input_group, setelan_list);
    }
}

static void btn_performa_back_cb(lv_event_t * e) {
    if (performa_list != NULL) {
        lv_obj_del(performa_list);
        performa_list = NULL;
    }
    hmi_menu_show_setelan();
}

void hmi_menu_show_performa(void) {
    if (hmi_input_group != NULL) {
        lv_group_remove_all_objs(hmi_input_group);
    }

    performa_list = lv_list_create(lv_scr_act());
    lv_obj_set_size(performa_list, 480, 290);
    lv_obj_set_pos(performa_list, 0, 30);

    lv_list_add_btn(performa_list, NULL, "Arus Peltier (A)");
    lv_list_add_btn(performa_list, NULL, "Kecepatan Kipas (%)");
    lv_list_add_btn(performa_list, NULL, "Simpan Pengaturan");
    lv_list_add_btn(performa_list, NULL, "Reset Pengaturan");

    lv_obj_t * btn_back = lv_list_add_btn(performa_list, NULL, "Kembali");
    lv_obj_add_event_cb(btn_back, btn_performa_back_cb, LV_EVENT_CLICKED, NULL);

    if (hmi_input_group != NULL) {
        lv_group_add_obj(hmi_input_group, performa_list);
    }
}

void hmi_menu_show_choc_list(uint8_t mode) {
    if (hmi_input_group != NULL) {
        lv_group_remove_all_objs(hmi_input_group);
    }

    choc_list = lv_list_create(lv_scr_act());
    lv_obj_set_size(choc_list, 480, 290);
    lv_obj_set_pos(choc_list, 0, 30);

    for (int i = 0; i < sizeof(mock_chocs) / sizeof(mock_chocs[0]); i++) {
        lv_obj_t * btn = lv_list_add_btn(choc_list, NULL, mock_chocs[i].name);
        lv_obj_add_event_cb(btn, btn_choc_select_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)mode);
    }

    lv_obj_t * btn_back = lv_list_add_btn(choc_list, NULL, "Kembali");
    lv_obj_add_event_cb(btn_back, btn_back_to_main_event_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)mode);

    if (hmi_input_group != NULL) {
        lv_group_add_obj(hmi_input_group, choc_list);
    }
}

static void btn_back_to_main_event_cb(lv_event_t * e) {
    uint8_t mode = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    
    if (choc_list != NULL) {
        lv_obj_del(choc_list);
        choc_list = NULL;
    }
    
    if (mode == MODE_EDIT_CHOC) {
        hmi_menu_show_setelan();
    } else {
        hmi_menu_show_main();
    }
}

static void btn_choc_select_cb(lv_event_t * e) {
    uint8_t mode = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    lv_obj_t * btn = lv_event_get_target(e);
    const char * raw_name = lv_list_get_btn_text(choc_list, btn);
    
    static char safe_choc_name[32];
    strncpy(safe_choc_name, raw_name, sizeof(safe_choc_name) - 1);
    safe_choc_name[sizeof(safe_choc_name) - 1] = '\0';
    
    if (choc_list != NULL) {
        lv_obj_del(choc_list);
        choc_list = NULL;
    }
    
    if (mode == MODE_EDIT_CHOC) {
        hmi_menu_show_choc_editor(safe_choc_name);
    } else {
        hmi_menu_show_konfirmasi(safe_choc_name, mode);
    }
}

static void btn_editor_back_cb(lv_event_t * e) {
    if (editor_cont != NULL) {
        lv_obj_del(editor_cont);
        editor_cont = NULL;
    }
    hmi_menu_show_choc_list(MODE_EDIT_CHOC);
}

void hmi_menu_show_choc_editor(const char * choc_name) {
    if (hmi_input_group != NULL) {
        lv_group_remove_all_objs(hmi_input_group);
    }

    editor_cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(editor_cont, 400, 200);
    lv_obj_center(editor_cont);

    lv_obj_t * label = lv_label_create(editor_cont);
    
    static char edit_buf[64];
    snprintf(edit_buf, sizeof(edit_buf), "Edit %s", choc_name);
    lv_label_set_text(label, edit_buf);
    
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 20);

    lv_obj_t * btn_back = lv_btn_create(editor_cont);
    lv_obj_align(btn_back, LV_ALIGN_BOTTOM_MID, 0, -20);
    lv_obj_t * label_back = lv_label_create(btn_back);
    lv_label_set_text(label_back, "Kembali");
    lv_obj_add_event_cb(btn_back, btn_editor_back_cb, LV_EVENT_CLICKED, NULL);

    if (hmi_input_group != NULL) {
        lv_group_add_obj(hmi_input_group, editor_cont);
    }
}

void hmi_menu_show_konfirmasi(const char * choc_name, uint8_t mode) {
    if (hmi_input_group != NULL) {
        lv_group_remove_all_objs(hmi_input_group);
    }

    konfirmasi_cont = lv_obj_create(lv_scr_act());
    lv_obj_set_size(konfirmasi_cont, 400, 200);
    lv_obj_center(konfirmasi_cont);

    lv_obj_t * label = lv_label_create(konfirmasi_cont);
    
    static char konf_buf[64];
    snprintf(konf_buf, sizeof(konf_buf), "Mulai %s untuk %s?", 
             mode == MODE_TEMPER ? "Temper" : "Preheat", choc_name);
    lv_label_set_text(label, konf_buf);
    
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 20);

    lv_obj_t * btn_confirm = lv_btn_create(konfirmasi_cont);
    lv_obj_align(btn_confirm, LV_ALIGN_BOTTOM_LEFT, 20, -20);
    lv_obj_t * label_confirm = lv_label_create(btn_confirm);
    lv_label_set_text(label_confirm, "Konfirmasi");
    lv_obj_add_event_cb(btn_confirm, btn_konfirmasi_start_cb, LV_EVENT_CLICKED, NULL);

    lv_obj_t * btn_back = lv_btn_create(konfirmasi_cont);
    lv_obj_align(btn_back, LV_ALIGN_BOTTOM_RIGHT, -20, -20);
    lv_obj_t * label_back = lv_label_create(btn_back);
    lv_label_set_text(label_back, "Kembali");
    lv_obj_add_event_cb(btn_back, btn_konfirmasi_back_cb, LV_EVENT_CLICKED, (void *)(uintptr_t)mode);

    if (hmi_input_group != NULL) {
        lv_group_add_obj(hmi_input_group, konfirmasi_cont);
    }
}

static void btn_konfirmasi_back_cb(lv_event_t * e) {
    uint8_t mode = (uint8_t)(uintptr_t)lv_event_get_user_data(e);
    if (konfirmasi_cont != NULL) {
        lv_obj_del(konfirmasi_cont);
        konfirmasi_cont = NULL;
    }
    hmi_menu_show_choc_list(mode);
}

static void btn_konfirmasi_start_cb(lv_event_t * e) {
    if (konfirmasi_cont != NULL) {
        lv_obj_del(konfirmasi_cont);
        konfirmasi_cont = NULL;
    }
    
    if (hmi_input_group != NULL) {
        lv_group_remove_all_objs(hmi_input_group);
        if (btn_buka_menu != NULL) {
            lv_group_add_obj(hmi_input_group, btn_buka_menu); 
        }
    }
}