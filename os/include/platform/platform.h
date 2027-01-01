#ifndef _PLATFORM_H_
#define _PLATFORM_H_

#include <kernel/devices/bus.h>

int platform_bus_init();

int platform_bus_scan();

extern struct bus platform_bus;

#endif