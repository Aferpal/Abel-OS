#ifndef _DEVICE_H_
#define _DEVICE_H_

#include <stdint.h>

typedef enum dev_resource_type {
    RES_MMIO,
    RES_PORT,
    RES_IRQ
} dev_resource_type_e;

typedef struct dev_resource {
    dev_resource_type_e type;
    uint32_t start;
    uint32_t length;
    uint32_t flags;
} dev_resource_t;

typedef uint32_t dev_t;
typedef struct device {

    dev_t id;
    const char* name;

    struct dev_resource* resource_table;
    uint32_t n_resources;

    struct device* parent;
    struct bus* bus;
    struct driver* driver;

    /* list attributes */
    struct device* next;
    struct device* prev;

    void* bus_data;
    void* priv_data;

} device_t;

uint32_t device_register(struct device*);
uint32_t device_deregister(struct device*);
struct dev_resource* device_get_resource(struct device* dev, dev_resource_type_e type, uint32_t idx);

uint32_t init_device_subsystem();

#endif
