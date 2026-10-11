/* Minimal Cortex-M startup for QEMU (M0/M3/M4 — identical vector layout). */
#include <stdint.h>

extern uint32_t _sidata, _sdata, _edata, _sbss, _ebss, _estack;
extern int  main(void);

/* C++ static constructors collected by the linker script. */
typedef void (*init_func_t)(void);
extern init_func_t __init_array_start[];
extern init_func_t __init_array_end[];

/* Provided by scmRTOS port: */
void PendSV_Handler(void);    /* os_target_asm.S */
void SysTick_Handler(void);   /* os_target.cpp   */

void Reset_Handler(void)
{
    uint32_t *src = &_sidata, *dst = &_sdata;
    while (dst < &_edata) *dst++ = *src++;
    for (dst = &_sbss; dst < &_ebss; ) *dst++ = 0;

    /* run C++ static constructors (OS::Kernel, service objects) */
    for (init_func_t *f = __init_array_start; f < __init_array_end; ++f)
        (*f)();

    main();
    for (;;) { }
}

void Default_Handler(void) { for (;;) { } }

#define WEAK_ALIAS(name) void name(void) __attribute__((weak, alias("Default_Handler")))
WEAK_ALIAS(NMI_Handler);
WEAK_ALIAS(HardFault_Handler);
WEAK_ALIAS(MemManage_Handler);
WEAK_ALIAS(BusFault_Handler);
WEAK_ALIAS(UsageFault_Handler);
WEAK_ALIAS(SVC_Handler);
WEAK_ALIAS(DebugMon_Handler);

__attribute__((section(".isr_vector"), used))
void (* const g_pfnVectors[])(void) =
{
    (void (*)(void))&_estack,   /*  0: initial SP            */
    Reset_Handler,              /*  1: reset                 */
    NMI_Handler,                /*  2                        */
    HardFault_Handler,          /*  3                        */
    MemManage_Handler,          /*  4                        */
    BusFault_Handler,           /*  5                        */
    UsageFault_Handler,         /*  6                        */
    0, 0, 0, 0,                 /*  7-10: reserved           */
    SVC_Handler,                /* 11                        */
    DebugMon_Handler,           /* 12                        */
    0,                          /* 13: reserved              */
    PendSV_Handler,             /* 14: context switch        */
    SysTick_Handler,            /* 15: system tick           */
};
