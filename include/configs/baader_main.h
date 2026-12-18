/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright 2019 NXP
 *
 * Baader BWB710 ("blueboard", baader_main), derived from imx8mp_evk.h.
 * Ported to the U-Boot 2026.04 CFG_* naming scheme.
 */

#ifndef __BAADER_MAIN_H
#define __BAADER_MAIN_H

#include <linux/sizes.h>
#include <linux/stringify.h>
#include <asm/arch/imx-regs.h>

/* Initial environment variables */
#define CFG_EXTRA_ENV_SETTINGS \
	"bootargs=console=ttymxc1,115200n8 loglevel=8 rw rootwait\0" \
	"loadaddr=0x60000000\0" \
	"fdt_high=0xffffffffffffffff\0" \
	"initrd_high=0xffffffffffffffff\0" \
	"do_fastboot=fastboot -l ${loadaddr} usb 0\0" \
	"do_bootstrap=bootm $loadaddr\0" \
	"eth1addr=12:34:56:78:90:ab\0" \
	"do_tftpboot=tftpboot $loadaddr baader-main/kernel-bootstrap.itb\0" \
	"ipaddr=10.42.0.99\0" \
	"serverip=10.42.0.1\0"

#if defined(CONFIG_CMD_NET)
#define CFG_FEC_MXC_PHYADDR		1
#endif

/* Link Definitions */
#define CFG_SYS_INIT_RAM_ADDR		0x40000000
#define CFG_SYS_INIT_RAM_SIZE		0x80000

/* Totally 2GB DDR */
#define CFG_SYS_SDRAM_BASE		0x40000000
#define PHYS_SDRAM			0x40000000
#define PHYS_SDRAM_SIZE			0x80000000	/* 2 GB */

#define CFG_MXC_UART_BASE		UART2_BASE_ADDR

#endif /* __BAADER_MAIN_H */
