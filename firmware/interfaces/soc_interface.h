#ifndef BMS_INTERFACES_SOC_INTERFACE_H
#define BMS_INTERFACES_SOC_INTERFACE_H

#include <stdbool.h>
#include <stddef.h>

#include "afe_interface.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    bool (*init)(void);
    bool (*update)(const afe_measurement_t *measurement);
    float (*get_state_of_charge)(void);
    float (*get_state_of_health)(void);
} soc_interface_t;

#ifdef __cplusplus
}
#endif

#endif // BMS_INTERFACES_SOC_INTERFACE_H
