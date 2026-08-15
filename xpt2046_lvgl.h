/* xpt2046_lvgl.h */
#ifndef XPT2046_LVGL_H
#define XPT2046_LVGL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

/* Calibration boundaries for raw 12-bit ADC values */
#ifndef XPT2046_RAW_X_MIN
#define XPT2046_RAW_X_MIN 200
#endif

#ifndef XPT2046_RAW_X_MAX
#define XPT2046_RAW_X_MAX 3800
#endif

#ifndef XPT2046_RAW_Y_MIN
#define XPT2046_RAW_Y_MIN 200
#endif

#ifndef XPT2046_RAW_Y_MAX
#define XPT2046_RAW_Y_MAX 3800
#endif

/* Orientation and inversion configurations */
#ifndef XPT2046_SWAP_XY
#define XPT2046_SWAP_XY 1
#endif

#ifndef XPT2046_INV_X
#define XPT2046_INV_X 0
#endif

#ifndef XPT2046_INV_Y
#define XPT2046_INV_Y 1
#endif

/* Initialize XPT2046 and register with LVGL */
void xpt2046_lvgl_init(void);

#ifdef __cplusplus
}
#endif

#endif /* XPT2046_LVGL_H */