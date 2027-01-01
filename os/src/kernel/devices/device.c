#include "kernel/devices/device.h"
#include "kernel/devices/driver.h"
#include "platform/platform.h"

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
    /* TODO */
    return 0;
}

struct dev_resource*
device_get_resource(struct device* dev, dev_resource_type_e type, uint32_t idx)
{
    if (!dev || !dev->resource_table || !dev->n_resources) {
        return 0;
    }

    struct dev_resource* res = dev->resource_table;
    uint32_t res_idx = 0;

    while (res_idx < dev->n_resources && (res[res_idx].type != type || idx > 0)) {
        if (res[res_idx].type == type) {
            idx--;
        }
        res_idx++;
    }

    if (res_idx == dev->n_resources) {
        return 0;
    }

    return &res[res_idx];
}

uint32_t
init_device_subsystem()
{
    /* init buses */
    platform_bus_init();
    //pci_bus_init() or bus_regsiter(&pci_bus);
    //usb_bus_init();

    /* register drivers */
    driver_subsystem_init();

    /* register devices */
    platform_bus_scan();
}