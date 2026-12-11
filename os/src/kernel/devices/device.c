#include "kernel/devices/device.h"
#include "kernel/devices/driver.h"

static struct {
    struct device* first_device;
    struct device* last_device;
    uint32_t n_devices;
} kdevice_list = { 0, 0, 0 };

static uint32_t 
kdevice_registry_append(struct device* dev) 
{
    if (!dev) {
        return 1;
    }

    if (!kdevice_list.n_devices) {
        kdevice_list.first_device = dev;
    }

    if (kdevice_list.last_device) {
        kdevice_list.last_device->next = dev;
    }

    dev->prev = kdevice_list.last_device;
    dev->id = kdevice_list.n_devices++;
    dev->next = 0;

    kdevice_list.last_device = dev;

    return 0;
}

uint32_t
device_register(struct device* dev)
{

    if (!dev) {
        return 1;
    }

    /* append to device registry */
    uint32_t rc = kdevice_registry_append(dev);

    if (rc) {
        return rc;
    }

    /* maybe try to find a match driver for this device? */
    /* who is responsible of matching a device? */

    /* 
     * pass this to driver module, knows which drivers are
     * registered and uses the bus match function
     */

    rc = driver_try_match_device(dev);

    if (!rc) {
        return rc;
    }

    return 0;
}

uint32_t
device_deregister(struct device* dev)
{

}