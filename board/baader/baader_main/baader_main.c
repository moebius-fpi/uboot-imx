// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright 2019 NXP
 */

#include <env.h>
#include <errno.h>
#include <init.h>
#include <miiphy.h>
#include <netdev.h>
#include <linux/delay.h>
#include <asm/global_data.h>
#include <asm/mach-imx/iomux-v3.h>
#include <asm-generic/gpio.h>
#include <asm/arch/imx8mp_pins.h>
#include <asm/arch/clock.h>
#include <asm/arch/sys_proto.h>
#include <asm/mach-imx/gpio.h>
#include <mmc.h>

DECLARE_GLOBAL_DATA_PTR;

int board_init(void)
{
	/*
	 * EQOS (RGMII) GPR and clock setup is done by the i.MX8MP SoC code
	 * (imx8mp_eqos_interface_init) when CONFIG_DWC_ETH_QOS is enabled.
	 */
	return 0;
}

/* U-Boot mmc device number -> Linux mmcblk number (identical on this board) */
int mmc_map_to_kernel_blk(int dev_no)
{
	return dev_no;
}

int board_late_init(void)
{
	int ret;
	u32 boot;
	u32 interface;

	ret = rom_api_query_boot_infor(QUERY_BT_DEV, &boot);

	if (ret != ROM_API_OKAY) {
		puts("ROMAPI: failure at query_boot_info\n");
		return false;
	}

	interface = boot >> 16;
	if (interface >= BT_DEV_TYPE_USB) {
		printf("booted from USB, starting fastboot to bootstrap it\n");
		env_set("bootcmd", "run do_fastboot");
	} else if (interface == BT_DEV_TYPE_MMC) {
		printf("booted from MMC\n");
	} else {
		printf("booted from unknown [%d]\n", interface);
	}
	return 0;
}
