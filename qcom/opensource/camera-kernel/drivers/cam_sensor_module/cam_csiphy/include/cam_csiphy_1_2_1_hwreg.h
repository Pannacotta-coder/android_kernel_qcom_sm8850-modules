/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (c) 2018-2021, The Linux Foundation. All rights reserved.
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * CSIPHY v1.2.1 (blair / SM6375, holi family), ported from the 6.1
 * techpack (cam_csiphy_1_2_1_hwreg.h) to the 6.12 per-lane layout used by
 * cam_csiphy_1_2_3_hwreg.h:
 *  - one lane-relative 2PH/3PH array applied at csiphy_ln_offsets[];
 *  - lane-specific registers outside the lane window (0x09xx-0x0Cxx) are
 *    CSIPHY_EDGE_CASE_REG_ADDR_SETTING and mapped by
 *    csiphy_reg_addr_func_1_2_1();
 *  - the 6.1 per-lane trailers {0x0800 mode} {0x0884 0x01} move to
 *    reset_exit, which runs once after cam_csiphy_config_dev().
 * Register values are unchanged from 6.1.
 */

#ifndef _CAM_CSIPHY_1_2_1_HWREG_H_
#define _CAM_CSIPHY_1_2_1_HWREG_H_

#include "../cam_csiphy_dev.h"

/*
 * 6.1 1.2.1 lane-specific block addresses:
 *   D-PHY lane @0x000/0x200/0x400/0x600, clk @0x700 -> 0x0900/0A00/0B00/0C00/0C80
 *   C-PHY lane @0x100/0x300/0x500                   -> 0x0990/0A90/0B90 (partial 0x0890)
 */
static uint32_t csiphy_reg_addr_func_1_2_1(uint32_t partial_offset,
	uint32_t lane_offset)
{
	switch (lane_offset) {
	case 0x100:
		return partial_offset + 0x100;
	case 0x300:
		return partial_offset + 0x200;
	case 0x500:
		return partial_offset + 0x300;
	default:
		return partial_offset + (lane_offset >> 1);
	}
}

struct cam_cphy_dphy_status_reg_params_t status_regs_1_2_1 = {
	.csiphy_3ph_status0_offset = 0x08B0,
	.csiphy_2ph_status0_offset = 0x0890,
	/* no refgen status poll on 1.2.1 (6.1 never did one) */
	.refgen_status_offset = 0x0000,
	.cphy_lane_status = {0x0358, 0x0758, 0x0B58},
	.csiphy_3ph_status_size = 20,
	.csiphy_2ph_status_size = 16,
};

struct csiphy_reg_t csiphy_lane_en_reg_1_2_1[] = {
	{0x0814, 0xD5, 0x00, CSIPHY_LANE_ENABLE},
};

struct csiphy_reg_t csiphy_common_reg_1_2_1[] = {
	{0x0818, 0x01, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x081C, 0x02, 0x00, CSIPHY_2PH_REGS},
	{0x081C, 0x52, 0x00, CSIPHY_3PH_REGS},
	{0x0800, 0x03, 0x01, CSIPHY_DEFAULT_PARAMS},
	{0x0800, 0x02, 0x00, CSIPHY_2PH_REGS},
	{0x0800, 0x0E, 0x00, CSIPHY_3PH_REGS},
};

struct csiphy_reg_t csiphy_reset_enter_reg_1_2_1[] = {
	{0x0818, 0x00, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x081C, 0x00, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0800, 0x01, 0x01, CSIPHY_DEFAULT_PARAMS},
};

struct csiphy_reg_t csiphy_reset_exit_reg_1_2_1[] = {
	{0x0800, 0x02, 0x00, CSIPHY_2PH_REGS},
	{0x0800, 0x00, 0x00, CSIPHY_2PH_COMBO_REGS},
	{0x0800, 0x0E, 0x00, CSIPHY_3PH_REGS},
	{0x0884, 0x01, 0x00, CSIPHY_2PH_REGS},
	{0x0884, 0x01, 0x00, CSIPHY_2PH_COMBO_REGS},
	{0x0884, 0x01, 0x00, CSIPHY_3PH_REGS},
};

struct csiphy_reg_t csiphy_irq_reg_1_2_1[] = {
	{0x082c, 0xFF, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0830, 0xFF, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0834, 0xFB, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0838, 0xFF, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x083c, 0x7F, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0840, 0xFF, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0844, 0xFF, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0848, 0xEF, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x084c, 0xFF, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0850, 0xFF, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0854, 0xFF, 0x00, CSIPHY_DEFAULT_PARAMS},
};

/* D-PHY data lane (6.1 lane 0 block, lane-relative) */
struct csiphy_reg_t csiphy_2ph_v1_2_1_reg[] = {
	{0x0030, 0x00, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0900, 0x05, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x0908, 0x10, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x0904, 0x00, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x0904, 0x07, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x0004, 0x0C, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x002C, 0x01, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0034, 0x07, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0010, 0x02, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x001C, 0x08, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x003C, 0xB8, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0008, 0x10, 0x00, CSIPHY_SETTLE_CNT_LOWER_BYTE},
	{0x0000, 0x8D, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0038, 0xFE, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0014, 0x80, 0x00, CSIPHY_DEFAULT_PARAMS},
};

/* D-PHY clock lane overrides (6.1 lane @0x700 block) */
struct csiphy_reg_t csiphy_2ph_v1_2_1_clk_ln_reg[] = {
	{0x0000, 0x80, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x000C, 0xA5, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0038, 0x1F, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0028, 0x04, 0x00, CSIPHY_2PH_SEC_CLK_LN_SETTINGS},
};

/* C-PHY lane (6.1 lane 0 block @0x100, lane-relative; 0x09xx -> partial 0x08xx) */
struct csiphy_reg_t csiphy_3ph_v1_2_1_reg[] = {
	{0x0890, 0x00, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x0894, 0x00, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x0898, 0x00, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x0890, 0x08, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x0894, 0x08, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x0898, 0x1A, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x088C, 0xAF, 0x01, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x005C, 0x46, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0068, 0xA0, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0004, 0x06, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x000C, 0x12, 0x00, CSIPHY_SETTLE_CNT_LOWER_BYTE},
	{0x0008, 0x00, 0x00, CSIPHY_SETTLE_CNT_HIGHER_BYTE},
	{0x0014, 0x20, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0050, 0x00, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0088, 0x00, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x008C, 0x7F, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0090, 0x7F, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0018, 0x3E, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x001C, 0x41, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0020, 0x41, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0024, 0x7F, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0028, 0x00, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x002C, 0x00, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0060, 0x02, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x00CC, 0x41, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x00DC, 0x50, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0884, 0x20, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x0888, 0x05, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x0880, 0x60, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x08AC, 0x35, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
	{0x08B0, 0x01, 0x00, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
};

/* C-PHY data-rate deltas (6.1 data_rate_delta_table_1_2_1, lane-relative) */
struct csiphy_reg_t datarate_121_2p5Gsps[] = {
	{0x0044, 0x32, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0064, 0x0B, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x006C, 0x25, 0x00, CSIPHY_DEFAULT_PARAMS},
};

struct csiphy_reg_t datarate_121_3p5Gsps[] = {
	{0x0044, 0xB2, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0064, 0x33, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x006C, 0x1D, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x08B4, 0x03, 0x01, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
};

struct csiphy_reg_t datarate_121_4p5Gsps[] = {
	{0x0044, 0xB2, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x0064, 0x33, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x006C, 0x25, 0x00, CSIPHY_DEFAULT_PARAMS},
	{0x08B4, 0x02, 0x01, CSIPHY_EDGE_CASE_REG_ADDR_SETTING},
};

#define CSIPHY_121_DR(_bw, _arr) \
	{ \
		.bandwidth = _bw, \
		.data_rate_reg_array_size = ARRAY_SIZE(_arr), \
		.data_rate_reg_array[0][0] = _arr, \
		.data_rate_reg_array[1][0] = _arr, \
		.data_rate_reg_array[2][0] = _arr, \
		.data_rate_reg_array[3][0] = _arr, \
	}

static struct data_rate_reg_info_t data_rate_settings_1_2_1[] = {
	/* (2.5 * 10**3 * 2.28) rounded value */
	CSIPHY_121_DR(5700000000, datarate_121_2p5Gsps),
	/* (3.5 * 10**3 * 2.28) rounded value */
	CSIPHY_121_DR(7980000000, datarate_121_3p5Gsps),
	/* (4.5 * 10**3 * 2.28) rounded value */
	CSIPHY_121_DR(10260000000, datarate_121_4p5Gsps),
};

struct data_rate_settings_t data_rate_delta_table_1_2_1 = {
	.num_data_rate_settings = ARRAY_SIZE(data_rate_settings_1_2_1),
	.data_rate_settings = data_rate_settings_1_2_1,
};

struct csiphy_reg_parms_t csiphy_v1_2_1 = {
	.mipi_csiphy_interrupt_status0_addr = 0x08B0,
	.mipi_csiphy_interrupt_clear0_addr = 0x0858,
	.mipi_csiphy_glbl_irq_cmd_addr = 0x0828,
	.size_offset_betn_lanes = 0x200,
	.status_reg_params = &status_regs_1_2_1,
	.csiphy_common_reg_array_size = ARRAY_SIZE(csiphy_common_reg_1_2_1),
	.csiphy_reset_enter_array_size = ARRAY_SIZE(csiphy_reset_enter_reg_1_2_1),
	.csiphy_reset_exit_array_size = ARRAY_SIZE(csiphy_reset_exit_reg_1_2_1),
	.csiphy_2ph_config_array_size = ARRAY_SIZE(csiphy_2ph_v1_2_1_reg),
	.csiphy_2ph_clk_cfg_array_size = ARRAY_SIZE(csiphy_2ph_v1_2_1_clk_ln_reg),
	.csiphy_3ph_config_array_size = ARRAY_SIZE(csiphy_3ph_v1_2_1_reg),
	.csiphy_interrupt_status_size = ARRAY_SIZE(csiphy_irq_reg_1_2_1),
	.csiphy_num_common_status_regs = 11,
	.aon_sel_params = NULL,	/* no AON camera on blair */
};

struct csiphy_ctrl_t ctrl_reg_1_2_1 = {
	.csiphy_common_reg = csiphy_common_reg_1_2_1,
	.csiphy_2ph_reg = csiphy_2ph_v1_2_1_reg,
	.csiphy_2ph_clk_ln_reg = csiphy_2ph_v1_2_1_clk_ln_reg,
	.csiphy_3ph_reg = csiphy_3ph_v1_2_1_reg,
	.csiphy_reg = &csiphy_v1_2_1,
	.csiphy_irq_reg = csiphy_irq_reg_1_2_1,
	.csiphy_reset_enter_regs = csiphy_reset_enter_reg_1_2_1,
	.csiphy_reset_exit_regs = csiphy_reset_exit_reg_1_2_1,
	.csiphy_lane_config_reg = csiphy_lane_en_reg_1_2_1,
	.csiphy_ln_offsets[DPHY_DATA_LANE_POS_0] = 0x0000,
	.csiphy_ln_offsets[DPHY_DATA_LANE_POS_1] = 0x0200,
	.csiphy_ln_offsets[DPHY_DATA_LANE_POS_2] = 0x0400,
	.csiphy_ln_offsets[DPHY_DATA_LANE_POS_3] = 0x0600,
	.csiphy_ln_offsets[DPHY_CLOCK_LANE_POS] = 0x0700,
	.csiphy_ln_offsets[CPHY_LANE_POS_0] = 0x0100,
	.csiphy_ln_offsets[CPHY_LANE_POS_1] = 0x0300,
	.csiphy_ln_offsets[CPHY_LANE_POS_2] = 0x0500,
	.data_rates_settings_table = &data_rate_delta_table_1_2_1,
	.csiphy_bist_reg = NULL,	/* no BIST/preamble data for 1.2.1 */
	.getclockvoting = get_clk_voting_dynamic,
	.csiphy_reg_addr_func = csiphy_reg_addr_func_1_2_1,
};

#endif /* _CAM_CSIPHY_1_2_1_HWREG_H_ */
