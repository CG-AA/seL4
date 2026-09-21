/*
 * Copyright 2026, Slime OS contributors
 *
 * SPDX-License-Identifier: GPL-2.0-only
 */

#include <config.h>
#include <stdint.h>
#include <util.h>
#include <machine/io.h>
#include <plat/machine/devices_gen.h>

#define SE_UART_TX_TRANS_LEN       0x270
#define SE_GENI_M_CMD0             0x600
#define SE_GENI_M_CMD_CTRL_REG     0x604
#define SE_GENI_M_IRQ_STATUS       0x610
#define SE_GENI_M_IRQ_CLEAR        0x618
#define SE_GENI_TX_FIFO            0x700
#define SE_GENI_RX_FIFO            0x780
#define SE_GENI_RX_FIFO_STATUS     0x804
#define SE_GENI_TX_WATERMARK       0x80c

#define M_CMD_DONE                 BIT(0)
#define M_CMD_ABORT                BIT(5)
#define M_GENI_CMD_ABORT           BIT(1)
#define M_TX_FIFO_WATERMARK        BIT(30)
#define RX_FIFO_WC_MASK            MASK(25)
#define UART_START_TX              BIT(27)
#define DEFAULT_TX_WATERMARK       2

#define UART_REG(offset) ((volatile uint32_t *)(UART_PPTR + (offset)))

static bool_t wait_for_irq(uint32_t mask)
{
    for (word_t remaining = BIT(24); remaining != 0; remaining--) {
        if ((*UART_REG(SE_GENI_M_IRQ_STATUS) & mask) != 0) {
            return true;
        }
    }
    return false;
}

/* A main-sequencer command that never reports done keeps the serial engine
 * active, and every later character would then wait on a watermark the
 * hardware no longer raises. Aborting leaves the engine able to accept the
 * next command, matching the Linux console's poll-done path. */
static void abort_main_command(void)
{
    *UART_REG(SE_GENI_M_CMD_CTRL_REG) = M_GENI_CMD_ABORT;
    wait_for_irq(M_CMD_ABORT);
    *UART_REG(SE_GENI_M_IRQ_CLEAR) = M_CMD_DONE | M_CMD_ABORT;
}

#ifdef CONFIG_PRINTING
void uart_drv_putchar(unsigned char c)
{
    *UART_REG(SE_GENI_TX_WATERMARK) = DEFAULT_TX_WATERMARK;
    *UART_REG(SE_UART_TX_TRANS_LEN) = 1;
    *UART_REG(SE_GENI_M_CMD0) = UART_START_TX;

    if (!wait_for_irq(M_TX_FIFO_WATERMARK)) {
        abort_main_command();
        return;
    }

    *UART_REG(SE_GENI_TX_FIFO) = c;
    *UART_REG(SE_GENI_M_IRQ_CLEAR) = M_TX_FIFO_WATERMARK;

    if (wait_for_irq(M_CMD_DONE)) {
        *UART_REG(SE_GENI_M_IRQ_CLEAR) = M_CMD_DONE;
    } else {
        abort_main_command();
    }
}
#endif /* CONFIG_PRINTING */

#ifdef CONFIG_DEBUG_BUILD
unsigned char uart_drv_getchar(void)
{
    while ((*UART_REG(SE_GENI_RX_FIFO_STATUS) & RX_FIFO_WC_MASK) == 0);
    return *UART_REG(SE_GENI_RX_FIFO) & 0xff;
}
#endif /* CONFIG_DEBUG_BUILD */
