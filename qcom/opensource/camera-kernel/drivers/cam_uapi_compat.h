/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * Compatibility with the msm-6.1 camera uapi.
 *
 * ctwo ships the stock (msm-6.1) camera HAL, which was built against the
 * 6.1 uapi headers.  The 6.12 camera uapi is not ABI compatible for five
 * structures:
 *
 *  - struct cam_icp_query_cap_cmd_v2: 6.12 packs it (360 bytes, fields
 *    after dev_info move), 6.1 is naturally aligned (368 bytes).
 *  - struct cam_isp_vfe_out_config_v2: 6.12 moved wm_config[] behind
 *    param_mask/params (same size, different layout).
 *  - struct cam_flash_query_curr: reserved grew from u16 to u32 and a
 *    trailing reserved1 was added (8 -> 12 bytes).
 *  - struct cam_sensor_res_info: params[3] grew to params[5] (92 -> 96).
 *  - struct cam_csiphy_aux_settings_params: params[2] grew to params[3]
 *    (24 -> 32).
 *
 * All of them are fixed here, for the targets that enable
 * CONFIG_CAM_UAPI_COMPAT_6_1, by keeping the 6.1 layouts local to the
 * driver and converting at the ioctl/blob boundary.  The uapi headers
 * themselves are not touched, so the 6.12 ABI stays valid for everyone
 * else.
 */
#ifndef __CAM_UAPI_COMPAT_H__
#define __CAM_UAPI_COMPAT_H__

#include <linux/slab.h>
#include <linux/string.h>
#include <linux/types.h>

#include <media/cam_defs.h>
#include <media/cam_icp.h>
#include <media/cam_isp.h>
#include <media/cam_sensor.h>

#if IS_ENABLED(CONFIG_CAM_UAPI_COMPAT_6_1)

/* struct cam_flash_query_curr as built by the 6.1 HAL */
struct cam_flash_query_curr_6_1 {
	__u16    reserved;
	__u8     opcode;
	__u8     cmd_type;
	__u32    query_current_ma;
} __attribute__((__packed__));

/* struct cam_icp_query_cap_cmd_v2 as built by the 6.1 HAL (not packed) */
struct cam_icp_query_cap_cmd_v2_6_1 {
	__u32                            version;
	struct cam_iommu_handle          dev_iommu_handle;
	struct cam_iommu_handle          cdm_iommu_handle;
	struct cam_icp_ver               fw_version;
	__u32                            num_dev_info;
	struct cam_icp_device_info       dev_info[CAM_ICP_MAX_NUM_OF_DEV_TYPES];
	__u32                            hw_fence_info_size;
	__u64                            hw_fence_info_hdl;
	__u32                            num_valid_params;
	__u32                            valid_param_mask;
	__u32                            params[5];
};

/* struct cam_isp_vfe_out_config_v2 as built by the 6.1 HAL */
struct cam_isp_vfe_out_config_v2_6_1 {
	__u32                           version;
	__u32                           num_ports;
	__u32                           reserved;
	struct cam_isp_vfe_wm_config_v2 wm_config[1];
	__u32                           param_mask;
	__u32                           params[5];
};

/* Blob sizes of the 6.1 HAL: the arrays at the end are shorter. */
#define CAM_SENSOR_RES_INFO_6_1_SIZE \
	(sizeof(struct cam_sensor_res_info) - 2 * sizeof(__u16))
#define CAM_CSIPHY_AUX_SETTINGS_6_1_SIZE \
	(sizeof(struct cam_csiphy_aux_settings_params) - sizeof(__u32))

static inline void cam_icp_query_cap_v2_from_6_1(
	struct cam_icp_query_cap_cmd_v2 *dst,
	const struct cam_icp_query_cap_cmd_v2_6_1 *src)
{
	dst->version = src->version;
	dst->dev_iommu_handle.non_secure = src->dev_iommu_handle.non_secure;
	dst->dev_iommu_handle.secure = src->dev_iommu_handle.secure;
	dst->cdm_iommu_handle.non_secure = src->cdm_iommu_handle.non_secure;
	dst->cdm_iommu_handle.secure = src->cdm_iommu_handle.secure;
	dst->fw_version = src->fw_version;
	dst->num_dev_info = src->num_dev_info;
	memcpy(dst->dev_info, src->dev_info, sizeof(dst->dev_info));
	dst->hw_fence_info_size = src->hw_fence_info_size;
	dst->hw_fence_info_hdl = src->hw_fence_info_hdl;
	dst->num_valid_params = src->num_valid_params;
	dst->valid_param_mask = src->valid_param_mask;
	memcpy(dst->params, src->params, sizeof(dst->params));
}

static inline void cam_icp_query_cap_v2_to_6_1(
	struct cam_icp_query_cap_cmd_v2_6_1 *dst,
	const struct cam_icp_query_cap_cmd_v2 *src)
{
	dst->version = src->version;
	dst->dev_iommu_handle.non_secure = src->dev_iommu_handle.non_secure;
	dst->dev_iommu_handle.secure = src->dev_iommu_handle.secure;
	dst->cdm_iommu_handle.non_secure = src->cdm_iommu_handle.non_secure;
	dst->cdm_iommu_handle.secure = src->cdm_iommu_handle.secure;
	dst->fw_version = src->fw_version;
	dst->num_dev_info = src->num_dev_info;
	memcpy(dst->dev_info, src->dev_info, sizeof(dst->dev_info));
	dst->hw_fence_info_size = src->hw_fence_info_size;
	dst->hw_fence_info_hdl = src->hw_fence_info_hdl;
	dst->num_valid_params = src->num_valid_params;
	dst->valid_param_mask = src->valid_param_mask;
	memcpy(dst->params, src->params, sizeof(dst->params));
}

/*
 * Convert a 6.1 cam_isp_vfe_out_config_v2 blob into the 6.12 layout.
 * Returns NULL on allocation failure.  The caller must kfree() the result.
 */
static inline struct cam_isp_vfe_out_config_v2 *
cam_isp_vfe_out_config_v2_from_6_1(
	const struct cam_isp_vfe_out_config_v2_6_1 *src, __u32 num_ports)
{
	struct cam_isp_vfe_out_config_v2 *dst;
	size_t size;

	if (!num_ports)
		return NULL;

	size = sizeof(*dst) + (num_ports - 1) *
		sizeof(struct cam_isp_vfe_wm_config_v2);
	dst = kzalloc(size, GFP_KERNEL);
	if (!dst)
		return NULL;

	dst->version = src->version;
	dst->num_ports = src->num_ports;
	dst->reserved = src->reserved;
	dst->param_mask = src->param_mask;
	memcpy(dst->params, src->params, sizeof(dst->params));
	memcpy(dst->wm_config, src->wm_config,
		num_ports * sizeof(struct cam_isp_vfe_wm_config_v2));

	return dst;
}

#endif /* CONFIG_CAM_UAPI_COMPAT_6_1 */

#endif /* __CAM_UAPI_COMPAT_H__ */
