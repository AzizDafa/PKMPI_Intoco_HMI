// hmi_inputs.c
#include "hmi_inputs.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"
#include "pico/stdlib.h"

#define PIN_ENC_A    18
#define PIN_ENC_B    19
#define PIN_ENC_P    20
#define PIN_PB_UP    21
#define PIN_PB_DOWN  22

#define DEBOUNCE_DELAY_MS 50

volatile int32_t encoder_diff = 0;
volatile bool enc_btn_pressed = false;
volatile bool pb_up_pressed = false;
volatile bool pb_down_pressed = false;

static volatile uint32_t last_enc_p_time = 0;
static volatile uint32_t last_pb_up_time = 0;
static volatile uint32_t last_pb_down_time = 0;
static volatile uint8_t enc_prev_state = 0;

static void hmi_gpio_callback(uint gpio, uint32_t events) {
    uint32_t current_time = to_ms_since_boot(get_absolute_time());

    if (gpio == PIN_ENC_A || gpio == PIN_ENC_B) {
        bool current_a = gpio_get(PIN_ENC_A);
        bool current_b = gpio_get(PIN_ENC_B);
        uint8_t current_state = (current_a << 1) | current_b;

        if (current_state != enc_prev_state) {
            if ((enc_prev_state == 0b00 && current_state == 0b01) ||
                (enc_prev_state == 0b01 && current_state == 0b11) ||
                (enc_prev_state == 0b11 && current_state == 0b10) ||
                (enc_prev_state == 0b10 && current_state == 0b00)) {
                encoder_diff++;
            } else if ((enc_prev_state == 0b00 && current_state == 0b10) ||
                       (enc_prev_state == 0b10 && current_state == 0b11) ||
                       (enc_prev_state == 0b11 && current_state == 0b01) ||
                       (enc_prev_state == 0b01 && current_state == 0b00)) {
                encoder_diff--;
            }
            enc_prev_state = current_state;
        }
    } else if (gpio == PIN_ENC_P) {
        if (events & GPIO_IRQ_EDGE_FALL) {
            if (current_time - last_enc_p_time > DEBOUNCE_DELAY_MS) {
                enc_btn_pressed = true;
                last_enc_p_time = current_time;
            }
        }
    } else if (gpio == PIN_PB_UP) {
        if (events & GPIO_IRQ_EDGE_FALL) {
            if (current_time - last_pb_up_time > DEBOUNCE_DELAY_MS) {
                pb_up_pressed = true;
                last_pb_up_time = current_time;
            }
        }
    } else if (gpio == PIN_PB_DOWN) {
        if (events & GPIO_IRQ_EDGE_FALL) {
            if (current_time - last_pb_down_time > DEBOUNCE_DELAY_MS) {
                pb_down_pressed = true;
                last_pb_down_time = current_time;
            }
        }
    }
}

void hmi_inputs_init(void) {
    gpio_init(PIN_ENC_A);
    gpio_set_dir(PIN_ENC_A, GPIO_IN);
    gpio_pull_up(PIN_ENC_A);

    gpio_init(PIN_ENC_B);
    gpio_set_dir(PIN_ENC_B, GPIO_IN);
    gpio_pull_up(PIN_ENC_B);

    enc_prev_state = (gpio_get(PIN_ENC_A) << 1) | gpio_get(PIN_ENC_B);

    gpio_init(PIN_ENC_P);
    gpio_set_dir(PIN_ENC_P, GPIO_IN);
    gpio_pull_up(PIN_ENC_P);

    gpio_init(PIN_PB_UP);
    gpio_set_dir(PIN_PB_UP, GPIO_IN);
    gpio_pull_up(PIN_PB_UP);

    gpio_init(PIN_PB_DOWN);
    gpio_set_dir(PIN_PB_DOWN, GPIO_IN);
    gpio_pull_up(PIN_PB_DOWN);

    gpio_set_irq_enabled_with_callback(PIN_ENC_A, GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL, true, &hmi_gpio_callback);
    
    gpio_set_irq_enabled(PIN_ENC_B, GPIO_IRQ_EDGE_RISE | GPIO_IRQ_EDGE_FALL, true);
    gpio_set_irq_enabled(PIN_ENC_P, GPIO_IRQ_EDGE_FALL, true);
    gpio_set_irq_enabled(PIN_PB_UP, GPIO_IRQ_EDGE_FALL, true);
    gpio_set_irq_enabled(PIN_PB_DOWN, GPIO_IRQ_EDGE_FALL, true);
}