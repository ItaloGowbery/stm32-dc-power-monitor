.syntax unified
.cpu cortex-m4
.thumb

.section .isr_vector, "a", %progbits
.balign 512
.global interrupt_vectors
interrupt_vectors:
    .word __stack_top, Reset_Handler
    .word Fault_Handler, Fault_Handler, Fault_Handler, Fault_Handler, Fault_Handler
    .word 0, 0, 0, 0
    .word Fault_Handler, Fault_Handler, 0, Fault_Handler, SysTick_Handler
    /* External IRQ slots 0 through SPI5_IRQn (85). None are enabled in M1. */
    .rept 86
    .word Fault_Handler
    .endr

.section .text.Reset_Handler, "ax", %progbits
.global Reset_Handler
.type Reset_Handler, %function
.thumb_func
Reset_Handler:
    cpsid i
    /* This routine uses registers only. It is safe before the C runtime. */
    bl board_hold_outputs_low

    ldr r0, =__data_load
    ldr r1, =__data_start
    ldr r2, =__data_end
1:  cmp r1, r2
    bhs 2f
    ldr r3, [r0], #4
    str r3, [r1], #4
    b 1b

2:  ldr r1, =__bss_start
    ldr r2, =__bss_end
    movs r3, #0
3:  cmp r1, r2
    bhs 4f
    str r3, [r1], #4
    b 3b

4:  bl main
    b Fault_Handler
.size Reset_Handler, . - Reset_Handler

.section .text.Fault_Handler, "ax", %progbits
.global Fault_Handler
.type Fault_Handler, %function
.thumb_func
Fault_Handler:
    cpsid i
    bl board_hold_outputs_low
5:  wfi
    b 5b
.size Fault_Handler, . - Fault_Handler
