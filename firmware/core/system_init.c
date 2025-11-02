#include "system_init.h"

#include <string.h>

#ifndef SYSTEM_MAX_TASKS
#define SYSTEM_MAX_TASKS 16U
#endif

static system_dependencies_t system_dependencies;
static system_task_t registered_tasks[SYSTEM_MAX_TASKS];
static size_t registered_task_count = 0U;

static void initialize_bsp_layers(void)
{
    if (system_dependencies.clock != NULL)
    {
        if (system_dependencies.clock->init != NULL)
        {
            system_dependencies.clock->init();
        }

        if (system_dependencies.clock->set_frequency != NULL && system_dependencies.clock_frequency_hz > 0U)
        {
            system_dependencies.clock->set_frequency(system_dependencies.clock_frequency_hz);
        }
    }

    if (system_dependencies.gpio != NULL && system_dependencies.gpio->configure != NULL)
    {
        /* Users are expected to configure GPIO pins in application code. */
    }

    if (system_dependencies.spi != NULL && system_dependencies.spi->init != NULL)
    {
        uint32_t bus = system_dependencies.default_spi_bus;
        uint32_t frequency = system_dependencies.default_spi_frequency_hz;
        spi_mode_t mode = system_dependencies.default_spi_mode;

        system_dependencies.spi->init(bus, mode, frequency);
    }

    if (system_dependencies.i2c != NULL && system_dependencies.i2c->init != NULL)
    {
        uint32_t bus = system_dependencies.default_i2c_bus;
        uint32_t frequency = system_dependencies.default_i2c_frequency_hz;

        system_dependencies.i2c->init(bus, frequency);
    }

    if (system_dependencies.uart != NULL && system_dependencies.uart->init != NULL)
    {
        uint32_t instance = system_dependencies.default_uart_instance;
        uint32_t baud = system_dependencies.default_uart_baud_rate;

        system_dependencies.uart->init(instance, baud);
    }
}

static void initialize_middleware_layers(void)
{
    if (system_dependencies.afe != NULL && system_dependencies.afe->init != NULL)
    {
        system_dependencies.afe->init();
    }

    if (system_dependencies.communication != NULL && system_dependencies.communication->init != NULL)
    {
        system_dependencies.communication->init();
    }

    if (system_dependencies.soc != NULL && system_dependencies.soc->init != NULL)
    {
        system_dependencies.soc->init();
    }
}

void system_init(const system_dependencies_t *dependencies)
{
    registered_task_count = 0U;

    if (dependencies == NULL)
    {
        memset(&system_dependencies, 0, sizeof(system_dependencies));
        return;
    }

    system_dependencies = *dependencies;

    if (system_dependencies.default_spi_frequency_hz == 0U)
    {
        system_dependencies.default_spi_frequency_hz = 1000000U;
    }

    if (system_dependencies.default_i2c_frequency_hz == 0U)
    {
        system_dependencies.default_i2c_frequency_hz = 400000U;
    }

    if (system_dependencies.default_uart_baud_rate == 0U)
    {
        system_dependencies.default_uart_baud_rate = 115200U;
    }

    initialize_bsp_layers();
    initialize_middleware_layers();
}

bool system_register_task(const system_task_t *task)
{
    if (task == NULL || task->callback == NULL)
    {
        return false;
    }

    if (registered_task_count >= SYSTEM_MAX_TASKS)
    {
        return false;
    }

    registered_tasks[registered_task_count++] = *task;
    return true;
}

void system_execute(void)
{
    if (registered_task_count == 0U)
    {
        return;
    }

    while (true)
    {
        for (size_t index = 0U; index < registered_task_count; ++index)
        {
            system_task_t *task = &registered_tasks[index];
            task->callback(task->context);
        }
    }
}
