/* xpt2046_spi.c */
#include "xpt2046_spi.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"

#define T_SCK_PIN   10
#define T_MOSI_PIN  11
#define T_MISO_PIN  12
#define T_CS_PIN    13
#define T_IRQ_PIN   14
#define T_SPI_INST  spi1

#define CMD_READ_X  0xD0
#define CMD_READ_Y  0x90

void xpt2046_init(void) {
    spi_init(T_SPI_INST, 2000000); // 2 MHz SPI clock

    gpio_set_function(T_SCK_PIN, GPIO_FUNC_SPI);
    gpio_set_function(T_MOSI_PIN, GPIO_FUNC_SPI);
    gpio_set_function(T_MISO_PIN, GPIO_FUNC_SPI);

    gpio_init(T_CS_PIN);
    gpio_set_dir(T_CS_PIN, GPIO_OUT);
    gpio_put(T_CS_PIN, 1);

    gpio_init(T_IRQ_PIN);
    gpio_set_dir(T_IRQ_PIN, GPIO_IN);
    gpio_pull_up(T_IRQ_PIN);
}

bool xpt2046_is_pressed(void) {
    return !gpio_get(T_IRQ_PIN); // Active LOW
}

static uint16_t xpt2046_read_adc(uint8_t cmd) {
    uint8_t tx[3] = {cmd, 0x00, 0x00};
    uint8_t rx[3] = {0};

    gpio_put(T_CS_PIN, 0);
    spi_write_read_blocking(T_SPI_INST, tx, rx, 3);
    gpio_put(T_CS_PIN, 1);

    return ((rx[1] << 8) | rx[2]) >> 3;
}

bool xpt2046_read_raw(uint16_t *x, uint16_t *y) {
    if (!xpt2046_is_pressed()) {
        return false;
    }

    uint16_t raw_x = xpt2046_read_adc(CMD_READ_X);
    uint16_t raw_y = xpt2046_read_adc(CMD_READ_Y);

    if (x) *x = raw_x;
    if (y) *y = raw_y;

    return true;
}