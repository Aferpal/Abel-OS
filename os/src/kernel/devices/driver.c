#include "kernel/devices/bus.h"
#include "kernel/devices/device.h"
#include "kernel/devices/driver.h"

static struct {
    struct driver* first_driver;
    struct driver* last_driver;
    uint32_t n_drivers;
} kdriver_list = { 0, 0, 0 };

static uint32_t 
kdriver_registry_append(struct driver* drv) 
{
    if (!drv) {
        return 1;
    }

    if (!kdriver_list.n_drivers) {
        kdriver_list.first_driver = drv;
    }

    if (kdriver_list.last_driver) {
        kdriver_list.last_driver->next = drv;
    }

    drv->prev = kdriver_list.last_driver;
    drv->next = 0;
    kdriver_list.n_drivers++;
    kdriver_list.last_driver = drv;

    return 0;
}

uint32_t
driver_register(struct driver* drv)
{
    if (!drv) {
        return 1;
    }

    uint32_t rc = kdriver_registry_append(drv);
    
    if (rc) {
        return rc;
    }

    /* maybe try to check on devices if any of them could match the current drv? */

    return 0;
}

uint32_t
driver_deregister(struct driver*)
{
    /* should get all devices, remove them with drv->remove and remove from driver list*/
    return 0;
}

uint32_t
driver_try_match_device(struct device* dev)
{

    if (!dev || !dev->bus || !dev->bus->match) {
        return 0;
    }

    struct driver* current_drv = kdriver_list.first_driver;
    for (uint32_t i = 0; i < kdriver_list.n_drivers; i++) {

        if (!current_drv) {
            break;
        }

        if (dev->bus->match(dev, current_drv)) {

            /* THEY MATCH, NOW ASSIGN THEM */
            dev->driver = current_drv;

            /* and init the device driver */
            if (current_drv->init(dev)) {
                dev->driver = 0;
                continue;
            }

            return 1;
        }

        current_drv = current_drv->next;
    }

    /* if we are here no driver was found */

    return 0;
}

extern struct driver* __driver_list_start[];
extern struct driver* __driver_list_end[];

uint32_t
driver_subsystem_init()
{
    uint32_t n_drivers = __driver_list_end - __driver_list_start;

    for (uint32_t i = 0; i < n_drivers; i++) {
        driver_register(__driver_list_start[i]);
    }
    
    return 0;
}