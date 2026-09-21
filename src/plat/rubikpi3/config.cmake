#
# Copyright 2026, Slime OS contributors
#
# SPDX-License-Identifier: GPL-2.0-only
#

declare_platform(rubikpi3 KernelPlatformRubikPi3 PLAT_RUBIKPI3 KernelArchARM)

if(KernelPlatformRubikPi3)
    declare_seL4_arch(aarch64)
    set(KernelArmCortexA55 ON)
    set(KernelArchArmV8a ON)
    set(KernelArmGicV3 ON)
    config_set(KernelARMPlatform ARM_PLAT rubikpi3)
    list(APPEND KernelDTSList "tools/dts/rubikpi3.dts")
    list(APPEND KernelDTSList "src/plat/rubikpi3/overlay-rubikpi3.dts")

    # CNTFRQ_EL0 and the KVM-enabled Linux boot both report 19.2 MHz. The
    # GICD_TYPER observation reported 928 SPIs, so the inclusive maximum IRQ
    # ID is 959 after the 16 SGIs and 16 PPIs.
    declare_default_headers(
        TIMER_FREQUENCY 19200000
        MAX_IRQ 959
        NUM_PPI 32
        TIMER drivers/timer/arm_generic.h
        INTERRUPT_CONTROLLER arch/machine/gic_v3.h
        KERNEL_WCET 10u
    )
endif()

add_sources(
    DEP "KernelPlatformRubikPi3"
    CFILES src/arch/arm/machine/gic_v3.c src/arch/arm/machine/l2c_nop.c
)
