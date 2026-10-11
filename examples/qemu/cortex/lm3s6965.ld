/* Linker script for QEMU lm3s6965evb (Cortex-M3): 256K flash @0, 64K SRAM @0x20000000 */
ENTRY(Reset_Handler)

/* 16K RAM window kept small so the same image fits lm3s6965evb (64K),
   mps2-an386 and microbit/nRF51 (16K) alike. */
_estack = 0x20004000;   /* top of 16K SRAM */

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 16K
}

SECTIONS
{
    .isr_vector : { KEEP(*(.isr_vector)) } > FLASH

    .text :
    {
        *(.text*)
        *(.rodata*)
        *(.glue_7) *(.glue_7t)
        . = ALIGN(4);           /* keep the .data load image word-aligned (M0 faults otherwise) */
    } > FLASH

    .ARM.exidx : { *(.ARM.exidx*) } > FLASH

    .init_array :
    {
        __init_array_start = .;
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array*))
        __init_array_end = .;
    } > FLASH

    _sidata = LOADADDR(.data);
    .data :
    {
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT> FLASH

    .bss :
    {
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM
}
