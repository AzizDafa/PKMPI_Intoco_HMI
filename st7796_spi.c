/* st7796_spi.c */
#include "st7796_spi.h"
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"

#define ST7796_SPI_PORT spi0

void st7796_write_cmd(uint8_t cmd) {
    gpio_put(ST7796_CS_PIN, 0);
    gpio_put(ST7796_DC_PIN, 0);
    spi_write_blocking(ST7796_SPI_PORT, &cmd, 1);
    gpio_put(ST7796_CS_PIN, 1);
}

void st7796_write_data(uint8_t data) {
    gpio_put(ST7796_CS_PIN, 0);
    gpio_put(ST7796_DC_PIN, 1);
    spi_write_blocking(ST7796_SPI_PORT, &data, 1);
    gpio_put(ST7796_CS_PIN, 1);
}

void st7796_write_data_block(const uint8_t *data, size_t len) {
    if (len == 0) return;
    gpio_put(ST7796_CS_PIN, 0);
    gpio_put(ST7796_DC_PIN, 1);
    spi_write_blocking(ST7796_SPI_PORT, data, len);
    gpio_put(ST7796_CS_PIN, 1);
}

void st7796_set_baudrate(uint32_t baud) {
    spi_set_baudrate(ST7796_SPI_PORT, baud);
}

void st7796_init(void) {
    /* 1. Initialize SPI at safe initialization speed */
    spi_init(ST7796_SPI_PORT, ST7796_INIT_BAUD);
    
    gpio_set_function(ST7796_MOSI_PIN, GPIO_FUNC_SPI);
    gpio_set_function(ST7796_SCK_PIN, GPIO_FUNC_SPI);
    
    /* 2. Configure control and backlight pins */
    gpio_init(ST7796_RST_PIN);
    gpio_set_dir(ST7796_RST_PIN, GPIO_OUT);
    
    gpio_init(ST7796_CS_PIN);
    gpio_set_dir(ST7796_CS_PIN, GPIO_OUT);
    gpio_put(ST7796_CS_PIN, 1); /* Deselect */
    
    gpio_init(ST7796_DC_PIN);
    gpio_set_dir(ST7796_DC_PIN, GPIO_OUT);
    
    gpio_init(ST7796_LED_PIN);
    gpio_set_dir(ST7796_LED_PIN, GPIO_OUT);
    gpio_put(ST7796_LED_PIN, 1); /* Backlight ON */
    
    /* 3. Hardware Reset Sequence */
    gpio_put(ST7796_RST_PIN, 1);
    sleep_ms(10);
    gpio_put(ST7796_RST_PIN, 0);
    sleep_ms(10);
    gpio_put(ST7796_RST_PIN, 1);
    sleep_ms(120); /* Wait for hardware reset execution */
    
    /* 4. Mandatory ST7796 Initialization Command Sequence */
    
    /* Sleep Out */
    st7796_write_cmd(0x11);
    sleep_ms(120);
    
    /* Command Set Control (Enable Extension Commands) */
    st7796_write_cmd(0xF0);
    st7796_write_data(0xC3);
    st7796_write_cmd(0xF0);
    st7796_write_data(0x96);

    /* MADCTL - Landscape Mode (MV=1, BGR=1) -> 0x28 */
    st7796_write_cmd(0x36);
    st7796_write_data(0x28); 
    
    /* Pixel Format Set (COLMOD) - 16-bit RGB565 */
    st7796_write_cmd(0x3A);
    st7796_write_data(0x55);
    
    /* Display Inversion Off */
    st7796_write_cmd(0x20);

    /* Display On */
    st7796_write_cmd(0x29);
    sleep_ms(20);
}