#ifndef BMS_BSP_UART_H
#define BMS_BSP_UART_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    void (*init)(uint32_t instance, uint32_t baud_rate);
    bool (*transmit)(uint32_t instance, const uint8_t *data, size_t length);
    bool (*receive)(uint32_t instance, uint8_t *data, size_t length);
} uart_driver_t;

#ifdef __cplusplus
}
#endif

#endif // BMS_BSP_UART_H
