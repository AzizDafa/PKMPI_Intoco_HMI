/* xpt2046_spi.h */
#ifndef XPT2046_SPI_H
#define XPT2046_SPI_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

void xpt2046_init(void);
bool xpt2046_is_pressed(void);
bool xpt2046_read_raw(uint16_t *x, uint16_t *y);

#ifdef __cplusplus
}
#endif

#endif /* XPT2046_SPI_H */