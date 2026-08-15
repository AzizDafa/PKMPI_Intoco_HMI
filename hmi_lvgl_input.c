/* hmi_lvgl_input.c */
#include "hardware/sync.h"
#include "hmi_lvgl_input.h"
#include "hmi_inputs.h"

bool hmi_is_fine_step = false;
lv_group_t * hmi_input_group = NULL;

void hmi_encoder_read_cb(lv_indev_drv_t * indev_drv, lv_indev_data_t * data) {
    (void)indev_drv; /* Unused parameter */
    
    /* Initialize encoder diff to 0 per call */
    data->enc_diff = 0;

/* Rough Step (Encoder) */
    int32_t clicks = encoder_diff / 4;
    
    if (clicks != 0) {
        data->enc_diff = (int16_t)clicks;
        
        /* MICRO-LOCK: Prevent ISR from mutating encoder_diff during subtraction */
        uint32_t saved_irq = save_and_disable_interrupts();
        encoder_diff -= (clicks * 4);
        restore_interrupts(saved_irq);
        
        hmi_is_fine_step = false;
    }
    /* Fine Step (Buttons) */
    else {
        if (pb_up_pressed) {
            data->enc_diff = 1;
            hmi_is_fine_step = true;
            pb_up_pressed = false;
        } else if (pb_down_pressed) {
            data->enc_diff = -1;
            hmi_is_fine_step = true;
            pb_down_pressed = false;
        }
    }

    /* Enter Button */
    if (enc_btn_pressed) {
        data->state = LV_INDEV_STATE_PR;
        enc_btn_pressed = false;
    } else {
        data->state = LV_INDEV_STATE_REL;
    }
}

void hmi_lvgl_input_init(void) {
    /* 
     * The input device driver structure must be static so it remains 
     * valid after the initialization function returns. 
     */
    static lv_indev_drv_t indev_drv;
    
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_ENCODER;
    indev_drv.read_cb = hmi_encoder_read_cb;
    
    lv_indev_t * indev = lv_indev_drv_register(&indev_drv);
    
    hmi_input_group = lv_group_create();
    lv_indev_set_group(indev, hmi_input_group);
}