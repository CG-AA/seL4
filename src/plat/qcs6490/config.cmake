#
# Copyright 2026, Slime OS contributors
#
# SPDX-License-Identifier: GPL-2.0-only
#

declare_platform(qcs6490 KernelPlatformQCS6490 PLAT_QCS6490 KernelArchARM)

if(KernelPlatformQCS6490)
    declare_seL4_arch(aarch64)
    set(KernelArmCortexA55 ON)
    set(KernelArchArmV8a ON)
    set(KernelArmGicV3 ON)
    config_set(KernelARMPlatform ARM_PLAT dragon-q6a)
    list(APPEND KernelDTSList "tools/dts/dragon-q6a.dts")
    list(APPEND KernelDTSList "src/plat/qcs6490/overlay-dragon-q6a.dts")

    # CNTFRQ_EL0 reads 19.2 MHz on the board. GICD_TYPER reads 0x7b041d there:
    # ITLinesNumber is 29, so the distributor has 960 interrupt IDs and the
    # inclusive maximum is 959.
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
    DEP "KernelPlatformQCS6490"
    CFILES src/arch/arm/machine/gic_v3.c src/arch/arm/machine/l2c_nop.c
)
