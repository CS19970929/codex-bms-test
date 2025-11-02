#ifndef BMS_BSP_I2C_H
#define BMS_BSP_I2C_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    void (*init)(uint32_t bus, uint32_t frequency_hz);
    bool (*write)(uint32_t bus, uint8_t address, const uint8_t *data, size_t length);
    bool (*read)(uint32_t bus, uint8_t address, uint8_t *data, size_t length);
} i2c_driver_t;

#ifdef __cplusplus
}
#endif

#endif // BMS_BSP_I2C_H
