/* SPDX-License-Identifier: BSD-3-Clause */
/*
 * Linker script template (generated to gcc_arm.ld)
 * Copied from hal/project/rk3576-64/GCC/gcc_arm.ld.S for a local project.
 */

/* Program Entry, set to mark it as "used" and avoid gc */

#include "hal_conf.h"

MEMORY
{
    SRAM  (rxw) : ORIGIN = SRAM_BASE, LENGTH = SRAM_SIZE        /* SYSTEM SRAM */
#ifdef NC_MEM_SIZE
    DRAM  (rxw) : ORIGIN = FIRMWARE_BASE, LENGTH = DRAM_SIZE - NC_MEM_SIZE   /* DRAM */
    NCRAM (rxw) : ORIGIN = NC_MEM_BASE, LENGTH =  NC_MEM_SIZE   /* NCRAM */
#else
    DRAM  (rxw) : ORIGIN = FIRMWARE_BASE, LENGTH = DRAM_SIZE    /* DRAM */
#endif
    SHMEM (rxw) : ORIGIN = SHMEM_BASE, LENGTH = SHMEM_SIZE      /* shared memory for all cpu */
    LINUX_RPMSG (rxw) : ORIGIN = LINUX_RPMSG_BASE, LENGTH = LINUX_RPMSG_SIZE /* shared memory for linux rpmsg */
}

ENTRY(Reset_Handler)

__STACK_SIZE = 0x1000;

__TTB_SIZE = ((512 + 512 * 4) * 8);     // for 4GB memory
__SPINLOCK_MEM_SIZE = 0x100;
__SHARE_RPMSG_SIZE = 0x80000;

SECTIONS
{
    .text :
    {
        KEEP(*(RESET))                  /* Startup code */
        _stext = .;
        . = ALIGN(16);
        *(.text)
        *(.text.*)
        *(.rodata)
        *(.rodata*)
        *(.glue_7)
        *(.glue_7t)
        *(.gnu.linkonce.t*)

        . = ALIGN(16);
        _etext = .;
    } > DRAM

    .ARM.extab :
    {
        *(.ARM.extab* .gnu.linkonce.armextab.*)
    } > DRAM

    __exidx_start = .;
    .ARM.exidx :
    {
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        _sidata = .;
    } > DRAM
    __exidx_end = .;

    .zero.table :
    {
        . = ALIGN(8);
        __zero_table_start__ = .;
        QUAD (__bss_start__)
        QUAD ((__bss_end__ - __bss_start__) / 8)
        QUAD (__TTB_start__)
        QUAD ((__TTB_end__ - __TTB_start__) / 8)
        __zero_table_end__ = .;
    } > DRAM

    .copy.table :
    {
        . = ALIGN(8);
        __copy_table_start__ = .;
        __copy_table_end__ = .;
    } > DRAM

    . = ALIGN(4);

    .data :
    {
        *(.data)
        *(.data.*)
        . = ALIGN(16);
        *(.sdata)
        *(.sdata.*)
    } > DRAM

    . = ALIGN(16);

    .bss :
    {
        __bss_start__ = .;
        *(.bss)
        *(.bss.*)
        *(COMMON)
        . = ALIGN(16);
        __bss_end__ = .;
    } > DRAM
}

