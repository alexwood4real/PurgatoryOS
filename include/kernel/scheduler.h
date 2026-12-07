#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stddef.h>
#include <stdint.h>

/* Stack size per task in bytes: 8 KB */
#define TASK_STACK_SIZE (8 * 2014)

/* Current max tasks we are considering */
#define MAX_TASKS 8

typedef enum
    {
    TASK_READY,     /* in the run queue */
    TASK_RUNNING,   /* currently executing in CPU */
    TASK_BLOCKED,   /* waiting for an event */
    TASK_DEAD,      /* finished, slot can be reclaimed */

    TASK_COUNT
    } task_state_t;

typedef struct
    {
    /* static registers */
    uint64_t x19, x20, x21, x22, x23, x24;
    uint64_t x25, x26, x27, x28;
    uint64_t fp;    /* x29: frame pointer */
    uint64_t lr;    /* x30: link register / return address*/
    uint64_t sp;    /* stack pointer*/
    } cpu_context_t;

typedef struct
    {
    uint32_t        pid;            /* task id */
    task_state_t    state;          /* current scheduling state */
    cpu_context_t   ctx;            /* saved register state */
    uint8_t        *stack_base;     /* bottom of this tasks stack */
    size_t          stack_size;     /* stack size in bytes */
    void            (*entry)(void); /* entry function callback (debugging) */
    } pcb_t;

pcb_t *task_create(void (*entry)(void));
void scheduler_yield(void);
void scheduler_tick(void);
void scheduler_start(void);
void scheduler_init(void);

void context_switch(cpu_context_t *old, cpu_context_t *new_ctx);

#endif