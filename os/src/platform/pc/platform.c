#include <kernel/devices/device.h>
#include <kernel/devices/bus.h>
#include <kernel/devices/driver.h>
#include <string.h>

extern struct bus platform_bus;

static struct dev_resource ps2_kbd_resources[] = {
    {
        .type = RES_PORT,
        .start = 0x60,
        .length = 1,
        .flags = 0
    },
    {
        .type = RES_PORT,
        .start = 0x64,
        .length = 1,
        .flags = 0
    },
    {
        .type = RES_IRQ,
        .start = 1,
        .length = 1,
        .flags = 0
    }
};

static struct device platform_devices[] = {
    {
        .name = "i8042",
        .bus = &platform_bus,
        .bus_data = "PNP0303",
        .resource_table = ps2_kbd_resources,
        .n_resources = 3
    },
    {
        .name = "PC_SERIAL_1",
        .bus = &platform_bus,
        .bus_data = "UART_16550"
    },
    {
        .name = "PC_VGA",
        .bus = &platform_bus,
        .bus_data = "PC_VGA"
    }
};


uint32_t
_platform_bus_scan(struct bus* this)
{
    (void)this;

    /* register all the platform devices */
    for (int i = 0; i < 3; i++) {
        device_register(&platform_devices[i]);
    }

    return 0;
}