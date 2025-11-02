#ifndef BMS_BSP_GPIO_H
#define BMS_BSP_GPIO_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    GPIO_MODE_INPUT,
    GPIO_MODE_OUTPUT,
    GPIO_MODE_ALT_FUNCTION,
    GPIO_MODE_ANALOG
} gpio_mode_t;

typedef enum
{
    GPIO_PULL_NONE,
    GPIO_PULL_UP,
    GPIO_PULL_DOWN
} gpio_pull_t;

typedef struct
{
    void (*configure)(uint32_t port, uint32_t pin, gpio_mode_t mode, gpio_pull_t pull);
    void (*write)(uint32_t port, uint32_t pin, bool level);
    bool (*read)(uint32_t port, uint32_t pin);
    void (*toggle)(uint32_t port, uint32_t pin);
} gpio_driver_t;

#ifdef __cplusplus
}
#endif

#endif // BMS_BSP_GPIO_H
