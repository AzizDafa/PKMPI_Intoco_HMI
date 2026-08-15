/* st7796_spi.h */
#ifndef ST7796_SPI_H
#define ST7796_SPI_H

#include <stdint.h>
#include <stddef.h>

#define ST7796_RST_PIN  0
#define ST7796_CS_PIN   1
#define ST7796_DC_PIN   2
#define ST7796_MOSI_PIN 3
#define ST7796_SCK_PIN  6
#define ST7796_LED_PIN  7

#define ST7796_INIT_BAUD 10000000  /* 10 MHz safe init rate */
#define ST7796_FAST_BAUD 30000000  /* 30 MHz rendering rate */

void st7796_write_cmd(uint8_t cmd);
void st7796_write_data(uint8_t data);
void st7796_write_data_block(const uint8_t *data, size_t len);
void st7796_set_baudrate(uint32_t baud);
void st7796_init(void);

#endif /* ST7796_SPI_H */