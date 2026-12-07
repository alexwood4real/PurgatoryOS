#include <stdint.h>
#include "kernel/heap.h"
#include "kernel/scheduler.h"
#include "drivers/uart.h"

/* Defined in context_switch.S */
extern void context_switch(cpu_context_t *old, cpu_context_t *new_ctx);
extern void start_first_task(cpu_context_t *task);

static pcb_t *tasks[MAX_TASKS];
static int    task_count = 0;
static int    current_task;

/* own implementation of memset */
static void memset(void *ptr, size_t size)
    {
    uint8_t *p = (uint8_t*)ptr;
    for(size_t i = 0; i < size; i++)
        {
        p[i] = 0;
        }
    }

void scheduler_init(void)
    {
    for(int i = 0; i < MAX_TASKS; i++)
        {
        tasks[i] = NULL;
        }

    task_count = 0;
    current_task = 0;
    kprint("[sched] init: round-robin scheduler\n");
    }

pcb_t *task_create(void (*entry)(void))
    {
    pcb_t *pcb = kmalloc(sizeof(pcb_t));
    uint8_t *stack = kmalloc(TASK_STACK_SIZE);

    /* init to 0 */
    memset(pcb, sizeof(pcb_t));

    /* stack grows downwards */
    uint64_t stack_top = (uint64_t)(stack + TASK_STACK_SIZE) & ~(uint64_t)0xF;

    /* create process control block */
    pcb->pid = task_count;
    pcb->state = TASK_READY;
    pcb->entry = entry;
    pcb->stack_base = stack;
    pcb->stack_size = TASK_STACK_SIZE;

    /* lr = entry function address then starts task */
    pcb->ctx.sp = stack_top;
    pcb->ctx.lr = (uint64_t)entry;

    /* create tasks */
    tasks[task_count++] = pcb;
    return pcb;
    }

static void schedule_next(void)
    {
    if(task_count <= 1)
        {
        return;
        }

    int old_idx = current_task;
    int new_idx = (old_idx + 1) % task_count;

    /* skip dead tasks */
    int scanned = 0;
    while(tasks[new_idx]->state == TASK_DEAD)
        {
        new_idx = (new_idx + 1) % task_count;
        if(++scanned >= task_count)
            {
            return;
            }
        }

    /* only one runnable task */
    if(new_idx == old_idx)
        {
        return;
        }

    /* sschedule task */
    pcb_t *old = tasks[old_idx];
    pcb_t *new = tasks[new_idx];

    old->state = TASK_READY;
    new->state = TASK_RUNNING;
    current_task = new_idx;

    context_switch(&old->ctx, &new->ctx);
    }

/* Called by voluntarily by a task (cooperative) */
void scheduler_yield(void) { schedule_next(); }

/* Called by IRQ handler (preemptive) */
void scheduler_tick(void) { schedule_next(); }

void scheduler_start(void)
    {
    pcb_t *first = tasks[0];
    first->state = TASK_RUNNING;
    current_task = 0;
    start_first_task(&first->ctx);
    }
