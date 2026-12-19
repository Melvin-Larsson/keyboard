.syntax unified
.cpu cortex-m4
.thumb

/* =================================================
 * VECTOR TABLE
 * ================================================= */

.section .vectors, "a", %progbits
.balign 256

.word 0x20020000          // Initial stack pointer (128 KB RAM)
.word Reset_Handler      // Reset handler
.word Default_Handler    // NMI
.word Default_Handler    // HardFault
.word Default_Handler    // MemManage
.word Default_Handler    // BusFault
.word Default_Handler    // UsageFault
.word 0
.word 0
.word 0
.word 0
.word Default_Handler    // SVCall
.word Default_Handler    // Debug monitor
.word 0
.word Default_Handler    // PendSV
.word Default_Handler    // SysTick

/* 48 external interrupt vectors */
.rept 48
.word Default_Handler
.endr


/* =================================================
 * RESET HANDLER
 * ================================================= */

.section .text
.global Reset_Handler
.type Reset_Handler, %function
.thumb_func

Reset_Handler:

    /* P0 base address */
    LDR R0, =0x50000000

    /* P1 base address */
    LDR R1, =0x50000300

    /* GPIO output configuration */
    MOVS R2, #3

    /* P0.03 */
    STR R2, [R0, #0x70C]

    /* P0.04 */
    STR R2, [R0, #0x710]

    /* P0.05 */
    STR R2, [R0, #0x714]

    /* P1.09 */
    STR R2, [R1, #0x724]


loop:

    /* P0.03, P0.04, P0.05 HIGH */
    MOVS R2, #0x38
    STR R2, [R0, #0x508]

    /* P1.09 HIGH */
    MOVS R2, #0x200
    STR R2, [R1, #0x508]

    LDR R3, =1000000

delay1:
    SUBS R3, R3, #1
    BNE delay1

    /* P0.03, P0.04, P0.05 LOW */
    MOVS R2, #0x38
    STR R2, [R0, #0x50C]

    /* P1.09 LOW */
    MOVS R2, #0x200
    STR R2, [R1, #0x50C]

    LDR R3, =1000000

delay2:
    SUBS R3, R3, #1
    BNE delay2

    B loop


Default_Handler:
    B Default_Handler
