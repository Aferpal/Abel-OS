#ifndef _DEVICE_H_
#define _DEVICE_H_

#include <stdint.h>

typedef uint32_t dev_t;
typedef struct device {

    dev_t id;
    const char* name;

    struct device* parent;
    struct bus* bus;
    struct driver* driver;

    /* list attributes */
    struct device* next;
    struct device* prev;

    void* priv_data;

} device_t;

uint32_t device_register(struct device*);
uint32_t device_deregister(struct device*);

#endif
