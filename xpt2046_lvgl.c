/* xpt2046_lvgl.c */
#include "xpt2046_lvgl.h"
#include "xpt2046_spi.h"

#define XPT2046_DISP_WIDTH  480
#define XPT2046_DISP_HEIGHT 320

/* 3-sample median filter helper */
static bool xpt2046_get_filtered_raw(uint16_t *x, uint16_t *y)
{
    uint16_t x_buf[3] = {0};
    uint16_t y_buf[3] = {0};
    uint8_t valid_count = 0;

    for(int i = 0; i < 3; i++) {
        if(xpt2046_read_raw(&x_buf[valid_count], &y_buf[valid_count])) {
            valid_count++;
        }
    }

    if(valid_count == 3) {
        /* Sort X buffer */
        for(int i = 0; i < 2; i++) {
            for(int j = i + 1; j < 3; j++) {
                if(x_buf[i] > x_buf[j]) {
                    uint16_t temp = x_buf[i];
                    x_buf[i] = x_buf[j];
                    x_buf[j] = temp;
                }
            }
        }
        
        /* Sort Y buffer */
        for(int i = 0; i < 2; i++) {
            for(int j = i + 1; j < 3; j++) {
                if(y_buf[i] > y_buf[j]) {
                    uint16_t temp = y_buf[i];
                    y_buf[i] = y_buf[j];
                    y_buf[j] = temp;
                }
            }
        }
        
        /* Extract median */
        *x = x_buf[1];
        *y = y_buf[1];
    }
    else if (valid_count == 0) {
        return false; /* Hardware line went high during sampling */
    }
    else {
        /* Fallback if insufficient samples */
        *x = x_buf[valid_count - 1];
        *y = y_buf[valid_count - 1];
    }

    return true;
}

/* LVGL read callback */
static void xpt2046_lvgl_read_cb(lv_indev_drv_t * indev_drv, lv_indev_data_t * data)
{
    if(!xpt2046_is_pressed()) {
        data->state = LV_INDEV_STATE_REL;
        return;
    }

    uint16_t raw_x = 0;
    uint16_t raw_y = 0;

    /* Single call evaluates success AND populates the variables */
    if(!xpt2046_get_filtered_raw(&raw_x, &raw_y)) {
        data->state = LV_INDEV_STATE_REL;
        return; /* Abort ghost touch */
    }

    int32_t x_mapped = raw_x;
    int32_t y_mapped = raw_y;

    /* Clamp to calibration boundaries */
    if(x_mapped < XPT2046_RAW_X_MIN) x_mapped = XPT2046_RAW_X_MIN;
    if(x_mapped > XPT2046_RAW_X_MAX) x_mapped = XPT2046_RAW_X_MAX;
    if(y_mapped < XPT2046_RAW_Y_MIN) y_mapped = XPT2046_RAW_Y_MIN;
    if(y_mapped > XPT2046_RAW_Y_MAX) y_mapped = XPT2046_RAW_Y_MAX;

    /* Normalize to 0-10000 range (Safe from 32-bit overflow) */
    x_mapped = (x_mapped - XPT2046_RAW_X_MIN) * 10000 / (XPT2046_RAW_X_MAX - XPT2046_RAW_X_MIN);
    y_mapped = (y_mapped - XPT2046_RAW_Y_MIN) * 10000 / (XPT2046_RAW_Y_MAX - XPT2046_RAW_Y_MIN);

    int32_t screen_x, screen_y;

#if XPT2046_SWAP_XY
    /* Swapped orientation (e.g., Portrait touch panel on Landscape display) */
    screen_x = (y_mapped * XPT2046_DISP_WIDTH) / 10000;
    screen_y = (x_mapped * XPT2046_DISP_HEIGHT) / 10000;
#else
    /* Direct orientation */
    screen_x = (x_mapped * XPT2046_DISP_WIDTH) / 10000;
    screen_y = (y_mapped * XPT2046_DISP_HEIGHT) / 10000;
#endif

#if XPT2046_INV_X
    screen_x = XPT2046_DISP_WIDTH - 1 - screen_x;
#endif

#if XPT2046_INV_Y
    screen_y = XPT2046_DISP_HEIGHT - 1 - screen_y;
#endif

    data->point.x = (lv_coord_t)screen_x;
    data->point.y = (lv_coord_t)screen_y;
    data->state = LV_INDEV_STATE_PR;
}

/* Initialization and registration */
void xpt2046_lvgl_init(void)
{
    /* Initialize hardware SPI and touch controller */
    xpt2046_init();

    /* Register LVGL Input Device Driver */
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = xpt2046_lvgl_read_cb;
    
    lv_indev_drv_register(&indev_drv);
}