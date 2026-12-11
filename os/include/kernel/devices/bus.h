#ifndef _BUS_H_
#define _BUS_H_

#include <stdint.h>

struct driver;
struct device;

typedef struct bus {

    const char* name;

    uint32_t (*match)(struct device*, struct driver*);
    uint32_t (*scan)(struct bus*);

    struct bus* next;
    struct bus* prev;

} bus_t;

uint32_t bus_register(struct bus*);
uint32_t bus_deregister(struct bus*);

#endif