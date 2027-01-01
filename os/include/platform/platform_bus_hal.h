#ifndef _PLATFORM_BUS_HAL_
#define _PLATFORM_BUS_HAL_

#include <stdint.h>
#include <kernel/devices/bus.h>

uint32_t _platform_bus_scan(struct bus* this);

#endif