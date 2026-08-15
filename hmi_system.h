#ifndef HMI_SYSTEM_H
#define HMI_SYSTEM_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include "pico/sync.h"

typedef struct {
    float temp;
    float water;
    float ambient;
    int phase;
    int fan;
    int mixer;
    float peltier_current;
    uint32_t last_update_ms; // INJECTED: Watchdog timestamp for UI evaluation
} hmi_telemetry_t;

extern hmi_telemetry_t g_telemetry;
extern mutex_t g_telemetry_mutex;

void core1_entry(void);

#ifdef __cplusplus
}
#endif

#endif // HMI_SYSTEM_H