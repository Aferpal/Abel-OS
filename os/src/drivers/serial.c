#include "drivers/serial.h"
#include "arch/io_hal.h"

void init_rs232()
{
    arch_port_write8(PORT + 1, 0x00);    // Disable all interrupts
    arch_port_write8(PORT + 3, 0x80);    // Enable DLAB (set baud rate divisor)
    arch_port_write8(PORT + 0, 0x01);    // Set divisor to 3 (lo byte) 38400 baud
    arch_port_write8(PORT + 1, 0x00);    //                  (hi byte)
    arch_port_write8(PORT + 3, 0x03);    // 8 bits, no parity, one stop bit
    arch_port_write8(PORT + 2, 0xC7);    // Enable FIFO, clear them, with 14-byte threshold
    arch_port_write8(PORT + 4, 0x0B);    // IRQs enabled, RTS/DSR set
}

static int serial_received() {
   return arch_port_read8(PORT + 5) & 1;
}

uint8_t serial_getc()
{
    while(serial_received() == 0) {

    }

    return arch_port_read8(PORT);
}

static int is_transmit_empty() {
   return arch_port_read8(PORT + 5) & 0x20;
}

void serial_putc(uint8_t c) {
   while (is_transmit_empty() == 0);

   arch_port_write8(PORT,c);
}