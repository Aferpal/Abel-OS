#include "kernel/interrupt/irq.h"
#include "arch/irq_hal.h"

static irq_handler_t irq_handlers[MAX_IRQ_NUMBER];
static irq_handler_t irq_post_routine[MAX_IRQ_NUMBER];
static void*               irq_context[MAX_IRQ_NUMBER];


void
register_irq_handler(irq_vector_e irqn, irq_handler_t handler, void* ctx)
{
    irq_handlers[irqn] = handler;
    irq_context[irqn] = ctx;
}

void
register_irq_post_routine(irq_vector_e irqn, irq_handler_t handler, void* ctx)
{
    irq_post_routine[irqn] = handler;
    irq_context[irqn] = ctx;
}


void
unregister_irq_handler(irq_vector_e irqn)
{
    irq_handlers[irqn] = 0;
}

void
irq_dispatch(struct interrupt_frame* frame)
{
    
    irq_vector_e irqn = arch_vector_to_irqn(frame);
    
    if (irq_handlers[irqn]) {
        irq_handlers[irqn](frame, irq_context[irqn]);
    }

    arch_end_irq(irqn);

    if (irq_post_routine[irqn]) {
        irq_post_routine[irqn](frame, irq_context[irqn]);
    }

}