/* Clean, SES‑compatible linker script for nRF51822 */

ENTRY(Reset_Handler)

/* -------------------------------------------------------
   MEMORY MAP (adjust these two regions as needed)
   ------------------------------------------------------- */

MEMORY
{
    FLASH (rx) : ORIGIN = 0x1B000, LENGTH = 0x25000
    RAM   (rwx): ORIGIN = 0x20001870, LENGTH = 0x6790
}

/* -------------------------------------------------------
   SECTIONS
   ------------------------------------------------------- */

SECTIONS
{
    /* --- Code + read‑only data --- */
    .text :
    {
        KEEP(*(.isr_vector))
        *(.text*)
        *(.rodata*)
        KEEP(*(.init))
        KEEP(*(.fini))
    } > FLASH

    /* --- Exception tables --- */
    .ARM.extab :
    {
        *(.ARM.extab*)
    } > FLASH

    __exidx_start = .;
    .ARM.exidx :
    {
        *(.ARM.exidx*)
    } > FLASH
    __exidx_end = .;

    __etext = .;

    /* --- Initialized data (copied from FLASH to RAM) --- */
    .data : AT(__etext)
    {
        __data_start__ = .;
        *(.data*)
        . = ALIGN(4);
        __data_end__ = .;
    } > RAM

    /* --- Zero‑initialized data --- */
    .bss :
    {
        __bss_start__ = .;
        *(.bss*)
        *(COMMON)
        __bss_end__ = .;
    } > RAM

    /* --- Heap --- */
    .heap (COPY):
    {
        __HeapBase = .;
        KEEP(*(.heap*))
        __HeapLimit = .;
    } > RAM

    /* --- Stack --- */
    .stack_dummy (COPY):
    {
        KEEP(*(.stack*))
    } > RAM

    __StackTop   = ORIGIN(RAM) + LENGTH(RAM);
    __StackLimit = __StackTop - SIZEOF(.stack_dummy);
    PROVIDE(__stack = __StackTop);

    /* --- Safety check --- */
    ASSERT(__StackLimit >= __HeapLimit, "RAM overflow")
}

