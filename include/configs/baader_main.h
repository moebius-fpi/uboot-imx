/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright 2019 NXP
 */

#ifndef __IMX8MP_EVK_H
#define __IMX8MP_EVK_H

#include <linux/sizes.h>
#include <linux/stringify.h>
#include <asm/arch/imx-regs.h>

/* Initial environment variables */
#define CONFIG_EXTRA_ENV_SETTINGS		\
	"bootargs=console=ttymxc1,115200n8 loglevel=8 rw rootwait\0" \
	"loadaddr=0x60000000\0" \
	"fdt_high=0xffffffffffffffff\0"		\
	"initrd_high=0xffffffffffffffff\0" \
	"do_fastboot=fastboot -l ${loadaddr} usb 0\0" \
	"do_bootstrap=bootm $loadaddr\0" \
	"eth1addr=12:34:56:78:90:ab\0" \
	"do_tftpboot=tftpboot $loadaddr baader-main/kernel-bootstrap.itb\0" \
	"ipaddr=10.42.0.99\0" \
	"serverip=10.42.0.1\0" \

#define CONFIG_SYS_UBOOT_BASE	(QSPI0_AMBA_BASE + CONFIG_SYS_MMCSD_RAW_MODE_U_BOOT_SECTOR * 512)

#ifdef CONFIG_SPL_BUILD
/*#define CONFIG_ENABLE_DDR_TRAINING_DEBUG*/
#define CONFIG_POWER_PCA9450

#endif

#if defined(CONFIG_CMD_NET)
#define CONFIG_FEC_MXC_PHYADDR          1

#define PHY_ANEG_TIMEOUT 20000

#endif

/* Link Definitions */

#define CONFIG_SYS_INIT_RAM_ADDR	0x40000000
#define CONFIG_SYS_INIT_RAM_SIZE	0x80000


/* Totally 2GB DDR */
#define CONFIG_SYS_SDRAM_BASE		0x40000000
#define PHYS_SDRAM			0x40000000
#define PHYS_SDRAM_SIZE			0x80000000

#endif
