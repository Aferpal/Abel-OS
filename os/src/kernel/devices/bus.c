#include "kernel/devices/bus.h"


static struct {
    struct bus* first_bus;
    struct bus* last_bus;
    uint32_t n_buss;
} kbus_list = { 0, 0, 0 };

static uint32_t 
kbus_registry_append(struct bus* bus) 
{
    if (!bus) {
        return 1;
    }

    if (!kbus_list.n_buss) {
        kbus_list.first_bus = bus;
    }

    if (kbus_list.last_bus) {
        kbus_list.last_bus->next = bus;
    }

    bus->prev = kbus_list.last_bus;
    bus->next = 0;
    kbus_list.last_bus = bus;
    kbus_list.n_buss++;

    return 0;
}

uint32_t
bus_register(struct bus* bus)
{

    if (!bus) {
        return 1;
    }

    /* append to bus registry */
    uint32_t rc = kbus_registry_append(bus);

    if (rc) {
        return rc;
    }

    return 0;
}


uint32_t
bus_deregister(struct bus* bus)
{
    /* this should remove all devices attached to it too! */
}