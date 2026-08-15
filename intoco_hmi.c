 // intoco_hmi.c
#include <stdio.h> 
#include <stdlib.h>
#include <stdbool.h>
#include "pico/stdlib.h" 
#include "pico/multicore.h" 
#include "hardware/uart.h" 
#include "hardware/irq.h"
#include "hardware/gpio.h" // INJECTED: Explicit dependency resolution
#include "hmi_system.h" 

#define UART_ID uart0 
#define BAUD_RATE 115200 
#define UART_TX_PIN 16 
#define UART_RX_PIN 17 

#define RX_RING_SIZE 256

hmi_telemetry_t g_telemetry = {0}; 
mutex_t g_telemetry_mutex; 

// Volatile arrays for thread-safe IRQ to Main-Loop data passing
volatile uint8_t rx_ring[RX_RING_SIZE];
volatile uint16_t rx_head = 0;
volatile uint16_t rx_tail = 0;

void on_uart_rx() {
    while (uart_is_readable(UART_ID)) {
        uint8_t ch = uart_getc(UART_ID);
        uint16_t next_head = (rx_head + 1) % RX_RING_SIZE;

        if (next_head != rx_tail) {
            rx_ring[rx_head] = ch;
            rx_head = next_head;
        }
    }
}

void core1_entry(void) {
    uart_init(UART_ID, BAUD_RATE); 
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART); 
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART); 
    uart_set_format(UART_ID, 8, 1, UART_PARITY_NONE); 

    irq_set_exclusive_handler(UART0_IRQ, on_uart_rx);
    irq_set_enabled(UART0_IRQ, true);
    uart_set_irq_enables(UART_ID, true, false);

    char line_buf[128]; 
    int line_idx = 0; 
    bool buffer_overflow = false;

    while (1) {
        while (rx_tail != rx_head) {
            char c = (char)rx_ring[rx_tail];
            rx_tail = (rx_tail + 1) % RX_RING_SIZE;

            if (c == '\n') { 
                if (!buffer_overflow) {
                    line_buf[line_idx] = '\0'; 

                    float t = 0, w = 0, a = 0, c_val = 0;
                    int p = 0, f = 0, m = 0;
                    bool has_t = false, has_w = false, has_a = false, has_p = false, has_f = false, has_m = false, has_c = false;

                    char *ptr = line_buf;
                    // Robust substring isolation and parsing
                    while (*ptr) {
                        if (*ptr == 'T' && *(ptr+1) == ':') { t = strtof(ptr+2, &ptr); has_t = true; }
                        else if (*ptr == 'W' && *(ptr+1) == ':') { w = strtof(ptr+2, &ptr); has_w = true; }
                        else if (*ptr == 'A' && *(ptr+1) == ':') { a = strtof(ptr+2, &ptr); has_a = true; }
                        else if (*ptr == 'P' && *(ptr+1) == ':') { p = (int)strtol(ptr+2, &ptr, 10); has_p = true; }
                        else if (*ptr == 'F' && *(ptr+1) == ':') { f = (int)strtol(ptr+2, &ptr, 10); has_f = true; }
                        else if (*ptr == 'M' && *(ptr+1) == ':') { m = (int)strtol(ptr+2, &ptr, 10); has_m = true; }
                        else if (*ptr == 'C' && *(ptr+1) == ':') { c_val = strtof(ptr+2, &ptr); has_c = true; }
                        else { ptr++; }
                    }

                    // Micro-lock block: Execution time is bounded to variable assignments
                    mutex_enter_blocking(&g_telemetry_mutex); 
                    if (has_t) g_telemetry.temp = t; 
                    if (has_w) g_telemetry.water = w; 
                    if (has_a) g_telemetry.ambient = a; 
                    if (has_p) g_telemetry.phase = p; 
                    if (has_f) g_telemetry.fan = f; 
                    if (has_m) g_telemetry.mixer = m; 
                    if (has_c) g_telemetry.peltier_current = c_val; 
                    
                    // INJECTED: Update safety timestamp
                    g_telemetry.last_update_ms = to_ms_since_boot(get_absolute_time());
                    
                    mutex_exit(&g_telemetry_mutex); 
                }

                line_idx = 0; 
                buffer_overflow = false; 

            } else if (c != '\r') { 
                if (line_idx < (int)(sizeof(line_buf) - 1)) { 
                    if (!buffer_overflow) {
                        line_buf[line_idx++] = c; 
                    }
                } else {
                    buffer_overflow = true; 
                }
            }
        }
        tight_loop_contents();
    }
}

int main(void) {
    stdio_init_all(); 
    mutex_init(&g_telemetry_mutex); 
    multicore_launch_core1(core1_entry); 

    while (1) {
        // TODO: LVGL lv_timer_handler
    }

    return 0; 
}
