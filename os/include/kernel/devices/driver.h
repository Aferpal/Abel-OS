#ifndef _DRIVER_H_
#define _DRIVER_H_

#include <stdint.h>

#define MODULE_GENERIC_DRIVER(driver_struct) \
    static struct driver* __drv_##driver_struct \
    __attribute__((section(".driver_list"), used)) = &driver_struct

struct device;
struct bus;

struct compatible_device {
    struct bus* bus_type;
    void* data;
};

typedef struct driver {
    
    const char* name;
    struct compatible_device* match_table;

    uint32_t (*init)(struct device*);
    void (*remove)(struct device*);

    struct driver* next;
    struct driver* prev;

} driver_t;

uint32_t driver_register(struct driver*);
uint32_t driver_deregister(struct driver*);

uint32_t driver_try_match_device(struct device*);

uint32_t driver_subsystem_init();

#endif