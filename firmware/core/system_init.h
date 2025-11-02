#ifndef BMS_CORE_SYSTEM_INIT_H
#define BMS_CORE_SYSTEM_INIT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "clock.h"
#include "gpio.h"
#include "i2c.h"
#include "spi.h"
#include "uart.h"
#include "afe_interface.h"
#include "communication_interface.h"
#include "soc_interface.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*system_task_callback_t)(void *context);

typedef struct
{
    system_task_callback_t callback;
    void *context;
    uint32_t period_ms;
} system_task_t;

typedef struct
{
    const clock_driver_t *clock;
    const gpio_driver_t *gpio;
    const spi_driver_t *spi;
    const i2c_driver_t *i2c;
    const uart_driver_t *uart;
    const afe_interface_t *afe;
    const communication_interface_t *communication;
    const soc_interface_t *soc;
    uint32_t clock_frequency_hz;
    uint32_t default_spi_bus;
    spi_mode_t default_spi_mode;
    uint32_t default_spi_frequency_hz;
    uint32_t default_i2c_bus;
    uint32_t default_i2c_frequency_hz;
    uint32_t default_uart_instance;
    uint32_t default_uart_baud_rate;
} system_dependencies_t;

void system_init(const system_dependencies_t *dependencies);
bool system_register_task(const system_task_t *task);
void system_execute(void);

#ifdef __cplusplus
}
#endif

#endif // BMS_CORE_SYSTEM_INIT_H
