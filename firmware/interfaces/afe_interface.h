#ifndef BMS_INTERFACES_AFE_INTERFACE_H
#define BMS_INTERFACES_AFE_INTERFACE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    uint8_t cell_count;
    float cell_voltages[32];
    float temperature_celsius[8];
} afe_measurement_t;

typedef struct
{
    bool (*init)(void);
    bool (*start_conversion)(void);
    bool (*read_measurements)(afe_measurement_t *measurement);
    bool (*set_configuration)(const void *configuration, size_t length);
} afe_interface_t;

#ifdef __cplusplus
}
#endif

#endif // BMS_INTERFACES_AFE_INTERFACE_H
