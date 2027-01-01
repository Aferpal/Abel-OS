/**
 * The platform bus is a virtual bus
 * meant to add whatever devices are not
 * "automatically" discoverable
 */

#include <kernel/devices/device.h>
#include <kernel/devices/bus.h>
#include <kernel/devices/driver.h>
#include <platform/platform_bus_hal.h>
#include <string.h>
#include <kernel/printk.h>

static uint32_t platform_bus_match(struct device* dev, struct driver* drv);

struct bus platform_bus = {
    .name = "PLATFORM_BUS_PC",
    .match = &platform_bus_match,
    .scan = &_platform_bus_scan
};

static uint32_t
platform_bus_match(struct device* dev, struct driver* drv)
{
    printk("Looking for match between %s and %s\n", dev->name, drv->name);

    struct compatible_device* drv_match = drv->match_table;

    while(drv_match->bus_type != 0 || drv_match->data != 0) {

        if (drv_match->bus_type != &platform_bus) {
            drv_match++;
            continue;
        }

        if (strcmp((const char*)dev->bus_data, (const char*)drv_match->data) == 0) {
            return 1;
        }

        drv_match++;
    }

    return 0;
}



int
platform_bus_init()
{
    return bus_register(&platform_bus);
}

int 
platform_bus_scan()
{
    return platform_bus.scan(&platform_bus);
}