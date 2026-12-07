.section .text.context_switch
.global context_switch
.global start_first_task

/*
* void context_switch(cpu_context_t *old, cpu_context_t *new_ctx)
*   x0 = old - save registers here
*   x1 = new - restore registers here
*/
context_switch:
    /* save old tasks static registers */
    stp     x19, x20, [x0, #0]
    stp     x21, x22, [x0, #16]
    stp     x23, x24, [x0, #32]
    stp     x25, x26, [x0, #48]
    stp     x27, x28, [x0, #64]
    stp     x29, x30, [x0, #80] /* fp (x29) and lr (x30) */
    mov     x2, sp 
    str     x2,       [x0, #96] /* sp, can't use stp for sp directly */

    /* restore new tasks static registers */
    ldp     x19, x20, [x1, #0]
    ldp     x21, x22, [x1, #16]
    ldp     x23, x24, [x1, #32]
    ldp     x25, x26, [x1, #48]
    ldp     x27, x28, [x1, #64]
    ldp     x29, x30, [x1, #80] /* fp (x29) and lr (x30) */
    ldr     x2,       [x1, #96]
    mov     sp, x2    /* switch to new task stack */

    ret /* jump to new tasks saved lr */


/*
* void start_first_task(cpu_context_t *task)
*   x0 = task - loads registers 
*/
start_first_task:
    ldp     x19, x20, [x0, #0]
    ldp     x21, x22, [x0, #16]
    ldp     x23, x24, [x0, #32]
    ldp     x25, x26, [x0, #48]
    ldp     x27, x28, [x0, #64]
    ldp     x29, x30, [x0, #80]
    ldr     x2,       [x0, #96]
    mov     sp, x2 

    ret 
    