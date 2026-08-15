/* ========================================================================= */
/* hmi_ui_menu.h                                                             */
/* ========================================================================= */
#ifndef HMI_UI_MENU_H
#define HMI_UI_MENU_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"
#include <stdint.h>

typedef enum {
    MODE_TEMPER = 0,
    MODE_PREHEAT = 1,
    MODE_EDIT_CHOC = 2
} hmi_mode_t;

typedef struct {
    char name[32];             // Nama Jenis Cokelat
    float temp_heat_1;         // Temperatur pemanasan pertama
    float temp_cool;           // Temperatur pendinginan
    float temp_heat_2;         // Temperatur pemanasan kedua
    uint16_t duration_heat;    // Durasi penahanan panas
    uint16_t duration_cool;    // Durasi penahanan dingin
    uint16_t duration_final;   // Durasi penahanan akhir
    float temp_transition;     // Temperatur transisi pendinginan
} choc_profile_t;

/**
 * @brief Constructs and displays the dynamic menu engine.
 */
void hmi_menu_show_main(void);
void hmi_menu_show_choc_list(uint8_t mode);
void hmi_menu_show_konfirmasi(const char * choc_name, uint8_t mode);
void hmi_menu_show_setelan(void);
void hmi_menu_show_performa(void);
void hmi_menu_show_choc_editor(const char * choc_name);

#ifdef __cplusplus
}
#endif

#endif /* HMI_UI_MENU_H */