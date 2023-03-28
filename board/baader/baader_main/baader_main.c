// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright 2019 NXP
 */

#include <common.h>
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
#include <asm/arch/sys_proto.h>

DECLARE_GLOBAL_DATA_PTR;

static int setup_eqos(void)
{
	struct iomuxc_gpr_base_regs *gpr =
		(struct iomuxc_gpr_base_regs *)IOMUXC_GPR_BASE_ADDR;

	/* set INTF as RGMII, enable RGMII TXC clock */
	clrsetbits_le32(&gpr->gpr[1],
			IOMUXC_GPR_GPR1_GPR_ENET_QOS_INTF_SEL_MASK, BIT(16));
	setbits_le32(&gpr->gpr[1], BIT(19) | BIT(21));

	return set_clk_eqos(ENET_125MHZ);
}

int board_init(void)
{
	if (CONFIG_IS_ENABLED(DWC_ETH_QOS)) {
		(void)setup_eqos();
	}
	return 0;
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
