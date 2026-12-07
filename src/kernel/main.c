#include <stdint.h>
#include "drivers/uart.h"
#include "kernel/exceptions.h"
#include "kernel/gic.h"
#include "kernel/heap.h"
#include "kernel/mmu.h"
#include "kernel/scheduler.h"
#include "kernel/timer.h"

static void kprint_uint_inline(uint32_t n)
    {
    char buf[12];
    int pos = 11;
    buf[pos] = '\0';
    if(n == 0)
        {
        buf[--pos] = '0';
        }
    
    while(n > 0)
        {
        buf[--pos] = '0' + (n % 10);
        n /= 10;
        }

    kprint(&buf[pos]);
    }

static void task_a(void)
    {
    uint32_t count = 0;
    while(1)
        {
        kprint("[task A] count = ");
        kprint_uint_inline(count++);
        kprint("\n");
        scheduler_yield();
        }
    }

static void task_b(void)
    {
    uint32_t count = 0;
    while(1)
        {
        kprint("[task B] count = ");
        kprint_uint_inline(count++);
        kprint("\n");
        scheduler_yield();
        }
    }

void kernel_main(void) {
    /* Pages must be in place for any faults to get handled properly */
    mmu_init();

    /* Need the UART up for any debugging */
    uart_init();
    kprint("PurgatoryOS booting...\n");

    /* Install VBAR_EL1 before we unmask interrupts */
    exceptions_init();
    kprint("Exceptions: ready\n");

    /* GIC: enable the distributor and CPU interfaces */
    gic_init();
    kprint("GIC: ready\n");

    /* Timer: 500 ms interval, fires INTID 30 */
    timer_init(500u);
    kprint("Timer: armed\n");

    /* Init Heap before any dynamic allocation */
    heap_init();
    kprint("Heap: ready\n");

    /* Init the round-robin scheduler */
    scheduler_init();
    task_create(task_a);
    task_create(task_b);

    /* Unmask IRQs at the CPU */
    asm volatile("msr daifclr, #2");
    kprint("Interrupts enabled. Waiting for timer...\n");

    /* Start scheduler */
    kprint("Starting scheduler...\n");
    scheduler_start();

    /* Wait for Interrupts - Never Reached */
    while (1)
        {
        asm volatile("wfi");
        }
}