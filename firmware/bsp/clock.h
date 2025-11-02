#ifndef BMS_BSP_CLOCK_H
#define BMS_BSP_CLOCK_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    void (*init)(void);
    void (*set_frequency)(uint32_t hz);
    uint32_t (*get_frequency)(void);
} clock_driver_t;

#ifdef __cplusplus
}
#endif

#endif // BMS_BSP_CLOCK_H
