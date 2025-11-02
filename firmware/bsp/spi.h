#ifndef BMS_BSP_SPI_H
#define BMS_BSP_SPI_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    SPI_MODE_0,
    SPI_MODE_1,
    SPI_MODE_2,
    SPI_MODE_3
} spi_mode_t;

typedef struct
{
    void (*init)(uint32_t bus, spi_mode_t mode, uint32_t frequency_hz);
    bool (*transfer)(uint32_t bus, const uint8_t *tx_buffer, uint8_t *rx_buffer, size_t length);
} spi_driver_t;

#ifdef __cplusplus
}
#endif

#endif // BMS_BSP_SPI_H
