/* hmi_telemetry.h */
#ifndef HMI_TELEMETRY_H
#define HMI_TELEMETRY_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Telemetry dataset populated by Node 1 RepRap G-code stream.
 */
typedef struct {
    float choc_temp;        /* 'T': Chocolate Temperature (°C) */
    float water_temp;       /* 'W': Water Jacket Temperature (°C) */
    float ambient_temp;     /* 'A': Ambient Enclosure Temperature (°C) */
    int8_t phase;           /* 'P': Active Tempering Phase (Enum) */
    int8_t fan_speed;       /* 'F': Fan PWM Speed (0-100%) */
    int8_t mixer_state;     /* 'M': Mixer Motor State (0=Off, 1=CW) */
    float peltier_current;  /* 'C': Peltier Current Draw (Amps) */
    uint32_t last_update_ms;/* Timestamp of last valid packet receipt */
} hmi_telemetry_t;

void hmi_telemetry_init(void);
void hmi_telemetry_process(void);
bool hmi_telemetry_get_snapshot(hmi_telemetry_t *dest);

#ifdef __cplusplus
}
#endif

#endif /* HMI_TELEMETRY_H */