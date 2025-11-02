#ifndef BMS_INTERFACES_COMMUNICATION_INTERFACE_H
#define BMS_INTERFACES_COMMUNICATION_INTERFACE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    bool (*init)(void);
    bool (*send)(const uint8_t *data, size_t length);
    bool (*receive)(uint8_t *buffer, size_t buffer_length, size_t *received_length);
} communication_interface_t;

#ifdef __cplusplus
}
#endif

#endif // BMS_INTERFACES_COMMUNICATION_INTERFACE_H
