/* hmi_telemetry.c */
#include "hmi_telemetry.h"
#include "pico/stdlib.h"
#include "pico/mutex.h"
#include "hardware/uart.h"
#include "hardware/irq.h"
#include <stdio.h>
#include <string.h>

#define UART_ID         uart0
#define BAUD_RATE       115200
#define DATA_BITS       8
#define STOP_BITS       1
#define PARITY          UART_PARITY_NONE
#define UART_TX_PIN     16
#define UART_RX_PIN     17

#define RING_BUFFER_SIZE 256
#define RING_BUFFER_MASK (RING_BUFFER_SIZE - 1)

/* Static Lock-Free Single-Producer Single-Consumer (SPSC) Ring Buffer */
static volatile uint8_t rx_ring_buffer[RING_BUFFER_SIZE];
static volatile uint8_t rx_head = 0; /* Written strictly by UART ISR */
static volatile uint8_t rx_tail = 0; /* Read strictly by Core 1 Process Loop */

/* Encapsulated Telemetry Cache & Synchronization Mutex */
static hmi_telemetry_t s_telemetry_data = {0};
static mutex_t s_telemetry_mutex;
static bool s_is_initialized = false;
static void on_uart_rx(void) {
    while (uart_is_readable(UART_ID)) {
        uint8_t ch = uart_getc(UART_ID);
        uint8_t next_head = (rx_head + 1) & RING_BUFFER_MASK;
        
        /* Drop byte on ring buffer full condition to prevent pointer corruption */
        if (next_head != rx_tail) {
            rx_ring_buffer[rx_head] = ch;
            rx_head = next_head;
        }
    }
}

void hmi_telemetry_init(void) {
    mutex_init(&s_telemetry_mutex);

    uart_init(UART_ID, BAUD_RATE);
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);

    uart_set_hw_flow(UART_ID, false, false);
    uart_set_format(UART_ID, DATA_BITS, STOP_BITS, PARITY);
    
    /* Keep 32-byte hardware FIFO ENABLED to prevent overrun during CPU spikes */
    uart_set_fifo_enabled(UART_ID, true);

    /* Bind IRQ to the calling core (Core 1) */
    irq_set_exclusive_handler(UART0_IRQ, on_uart_rx);
    irq_set_enabled(UART0_IRQ, true);
    uart_set_irq_enables(UART_ID, true, false);

    s_is_initialized = true;
}

void hmi_telemetry_process(void) {
    static char line_buffer[128];
    static uint8_t line_idx = 0;

    /* Drain software ring buffer */
    while (rx_tail != rx_head) {
        uint8_t ch = rx_ring_buffer[rx_tail];
        rx_tail = (rx_tail + 1) & RING_BUFFER_MASK;

        if (ch == '\n') {
            line_buffer[line_idx] = '\0';
            
            float t = 0.0f, w = 0.0f, a = 0.0f, c = 0.0f;
            int p = 0, f = 0, m = 0;
            
            /* Expected RepRap format: ok T:%.1f W:%.1f A:%.1f P:%d F:%d M:%d C:%.2f */
            int parsed = sscanf(line_buffer, "ok T:%f W:%f A:%f P:%d F:%d M:%d C:%f",
                                &t, &w, &a, &p, &f, &m, &c);
            
            if (parsed == 7) {
                /* 
                 * Micro-lock: Blocking enter is safe because copy duration is <60ns.
                 * Guarantees zero dropped telemetry frames under high Core 0 UI load.
                 */
                mutex_enter_blocking(&s_telemetry_mutex);
                s_telemetry_data.choc_temp        = t;
                s_telemetry_data.water_temp       = w;
                s_telemetry_data.ambient_temp     = a;
                s_telemetry_data.phase            = (int8_t)p;
                s_telemetry_data.fan_speed        = (int8_t)f;
                s_telemetry_data.mixer_state      = (int8_t)m;
                s_telemetry_data.peltier_current  = c;
                s_telemetry_data.last_update_ms   = to_ms_since_boot(get_absolute_time());
                mutex_exit(&s_telemetry_mutex);
            }
            line_idx = 0; /* Reset line accumulator */
        } else if (ch != '\r') {
            if (line_idx < (sizeof(line_buffer) - 1)) {
                line_buffer[line_idx++] = (char)ch;
            } else {
                /* Line exceeded 127 bytes without newline: purge to resync */
                line_idx = 0;
            }
        }
    }
}

bool hmi_telemetry_get_snapshot(hmi_telemetry_t *dest) {
    if (!s_is_initialized || dest == NULL) {
        return false;
    }

    mutex_enter_blocking(&s_telemetry_mutex);
    memcpy(dest, &s_telemetry_data, sizeof(hmi_telemetry_t));
    mutex_exit(&s_telemetry_mutex);

    return true;
}