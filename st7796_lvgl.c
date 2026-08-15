/* st7796_lvgl.c */
#include "st7796_lvgl.h"
#include "st7796_spi.h"
#include "hardware/dma.h"
#include "hardware/irq.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"

#define DISP_HOR_RES 480
#define DISP_VER_RES 320
#define DRAW_BUF_LINES 40

static int dma_chan = -1;
static lv_disp_drv_t * active_disp_drv = NULL;

/* 1. Allocate two display draw buffers in static memory */
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf_1[DISP_HOR_RES * DRAW_BUF_LINES];
static lv_color_t buf_2[DISP_HOR_RES * DRAW_BUF_LINES];
static lv_disp_drv_t disp_drv;

/* 3. Implement a DMA completion interrupt handler */
static void dma_irq_handler(void) {
    if (dma_hw->ints0 & (1u << dma_chan)) {
        /* Clear the IRQ flag */
        dma_hw->ints0 = 1u << dma_chan; 

        /* Ensure SPI finishes shifting out the last byte from the TX FIFO */
        while (spi_get_hw(spi0)->sr & SPI_SSPSR_BSY_BITS) {
            tight_loop_contents();
        }

        /* Raise ST7796 CS HIGH */
        gpio_put(ST7796_CS_PIN, 1);

        /* Notify LVGL that flushing is complete */
        if (active_disp_drv) {
            lv_disp_flush_ready(active_disp_drv);
        }
    }
}

static void st7796_set_window(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2) {
    uint8_t dat[4];
    
    /* Set ST7796 Column Address (0x2A) */
    st7796_write_cmd(0x2A);
    dat[0] = (x1 >> 8) & 0xFF;
    dat[1] = x1 & 0xFF;
    dat[2] = (x2 >> 8) & 0xFF;
    dat[3] = x2 & 0xFF;
    st7796_write_data_block(dat, 4);

    /* Set ST7796 Row Address (0x2B) */
    st7796_write_cmd(0x2B);
    dat[0] = (y1 >> 8) & 0xFF;
    dat[1] = y1 & 0xFF;
    dat[2] = (y2 >> 8) & 0xFF;
    dat[3] = y2 & 0xFF;
    st7796_write_data_block(dat, 4);
}

/* 4. Write st7796_lvgl_flush_cb(...) */
static void st7796_lvgl_flush_cb(lv_disp_drv_t * disp_drv, const lv_area_t * area, lv_color_t * color_p) {
    active_disp_drv = disp_drv;

    st7796_set_window(area->x1, area->y1, area->x2, area->y2);

    /* Issue RAM Write Command (0x2C) */
    st7796_write_cmd(0x2C);

    /* Drive CS LOW, set DC HIGH */
    gpio_put(ST7796_CS_PIN, 0);
    gpio_put(ST7796_DC_PIN, 1);

    uint32_t byte_count = (area->x2 - area->x1 + 1) * (area->y2 - area->y1 + 1) * sizeof(lv_color_t);

    /* Start the non-blocking DMA transfer of the color buffer payload */
    dma_channel_transfer_from_buffer_now(dma_chan, color_p, byte_count);
}

/* 5. Write st7796_lvgl_init(void) */
void st7796_lvgl_init(void) {
    /* Initialize st7796_init() and set fast baud rate */
    st7796_init();
    st7796_set_baudrate(ST7796_FAST_BAUD);

    /* 2. Claim an unallocated RP2040 DMA channel and configure it */
    dma_chan = dma_claim_unused_channel(true);
    dma_channel_config c = dma_channel_get_default_config(dma_chan);
    
    channel_config_set_transfer_data_size(&c, DMA_SIZE_8);
    channel_config_set_dreq(&c, DREQ_SPI0_TX);
    channel_config_set_read_increment(&c, true);
    channel_config_set_write_increment(&c, false);
    
    dma_channel_configure(
        dma_chan,
        &c,
        &spi_get_hw(spi0)->dr, /* Triggered 8-bit data transfers to spi_get_hw(spi0)->dr */
        NULL,
        0,
        false
    );

    /* Register the DMA channel/IRQ */
    dma_channel_set_irq0_enabled(dma_chan, true);
    irq_set_exclusive_handler(DMA_IRQ_0, dma_irq_handler);
    irq_set_enabled(DMA_IRQ_0, true);

    /* Configure the LVGL display driver structures */
    lv_disp_draw_buf_init(&draw_buf, buf_1, buf_2, DISP_HOR_RES * DRAW_BUF_LINES);

    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = DISP_HOR_RES;
    disp_drv.ver_res = DISP_VER_RES;
    disp_drv.flush_cb = st7796_lvgl_flush_cb;
    disp_drv.draw_buf = &draw_buf;
    
    /* Register the display driver with LVGL */
    lv_disp_drv_register(&disp_drv);
}