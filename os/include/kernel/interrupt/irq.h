#ifndef _IRQ_H_
#define _IRQ_H_

#include "kernel/interrupt/types.h"

#define MAX_IRQ_NUMBER 16

typedef uint32_t irq_vector_e;

typedef void (*irq_handler_t)(struct interrupt_frame*, void* ctx); 

void register_irq_handler(irq_vector_e, irq_handler_t, void*);

void register_irq_post_routine(irq_vector_e, irq_handler_t, void*);

void unregister_irq_handler(irq_vector_e);

void irq_dispatch(struct interrupt_frame*);

#endif