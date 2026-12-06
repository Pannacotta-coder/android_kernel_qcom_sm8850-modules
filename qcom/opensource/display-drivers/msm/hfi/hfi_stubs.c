// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * HFI entry-point stubs for targets that build the display driver without
 * CONFIG_MDSS_HFI.
 *
 * blair (SM6375) has no display processor, so its msm_drm build does not
 * define CONFIG_MDSS_HFI / CONFIG_MDSS_HFI_ADAPTER (and blair does not ship
 * the mm-drivers hfi_core module).  The 6.12 display source, however,
 * references the HFI entry points unconditionally: either from generic
 * helpers that are only *executed* when the display operation is HFI
 * (IS_DISP_OP_HFI(priv->disp_op)), or from static tables such as the
 * sde_hw_sspp / sde_hw_dspp / sde_hw_reg_dma_v1 hal ops that carry one HFI
 * slot next to the HWIO one.  Because every hfi_*.c implementation file is
 * only compiled under CONFIG_MDSS_HFI, a non-HFI build ends up with
 * unresolved hfi_* symbols at modpost time.
 *
 * Several HFI headers (hfi_crtc.h, hfi_plane.h, hfi_connector.h,
 * hfi_encoder.h, hfi_dbg.h and hfi_adapter.h) already carry their own
 * static inline fallbacks for this configuration; only the entry points that
 * are missing there are defined here.
 *
 * The symbols cannot be reached at runtime on a non-HFI target:
 * priv->disp_op is derived from the DT compatible ("qcom,sde-kms" =>
 * KMS_SDE => HWIO) and all HFI call paths are guarded by IS_DISP_OP_HFI().
 * They exist so that the module links; if one is ever hit it fails cleanly
 * instead of taking a NULL pointer.
 *
 * For HFI targets this translation unit is empty.
 */

#include <linux/errno.h>
#include <linux/types.h>

#include "hfi_adapter.h"
#include "hfi_kms.h"
#include "hfi_crtc.h"
#include "hfi_plane.h"
#include "hfi_connector.h"
#include "hfi_encoder.h"
#include "hfi_color_proc.h"
#include "hfi_dbg.h"
#include "hfi_msm_drv.h"
#include "hfi_utils.h"

#ifndef CONFIG_MDSS_HFI

/* msm/hfi/hfi_msm_drv.c */
int hfi_msm_drv_init(struct drm_device *dev)
{
	return 0;
}

int hfi_msm_drv_hfi_init(struct msm_drm_private *priv)
{
	return -EOPNOTSUPP;
}

/* msm/sde/hfi/hfi_kms.c */
int hfi_kms_init(struct sde_kms *sde_kms)
{
	return -EOPNOTSUPP;
}

int hfi_kms_reg_client(struct drm_device *dev)
{
	return -EOPNOTSUPP;
}

struct hfi_cmdbuf_t *hfi_kms_get_cmd_buf(struct hfi_kms *hfi_kms,
		u16 display_id, u32 cmd_type)
{
	return NULL;
}

int hfi_kms_get_catalog_data(struct hfi_kms *hfi_kms)
{
	return -EOPNOTSUPP;
}

int hfi_kms_send_trace_cfg(struct hfi_kms *hfi_kms, u32 enable)
{
	return -EOPNOTSUPP;
}

int hfi_kms_set_reg_dma_buffer(struct hfi_kms *hfi_kms,
		struct sde_reg_dma_buffer *buffer)
{
	return -EOPNOTSUPP;
}

int hfi_kms_send_idle_timer_ctrl(struct hfi_kms *hfi_kms, bool timer_state)
{
	return -EOPNOTSUPP;
}

/* msm/hfi/hfi_utils.c */
int hfi_util_u32_prop_helper_add_prop(
		struct hfi_util_u32_prop_helper *prop_helper, u32 prop_id,
		enum hfi_util_prop_type type, void *prop_value, u32 sz)
{
	return -EOPNOTSUPP;
}

int hfi_util_u32_prop_helper_add_prop_by_obj(
		struct hfi_util_u32_prop_helper *prop_helper, u32 prop_id,
		u32 obj_id, enum hfi_util_prop_type type, void *prop_value,
		u32 sz)
{
	return -EOPNOTSUPP;
}

int hfi_util_u32_prop_helper_reset(struct hfi_util_u32_prop_helper *prop_helper)
{
	return -EOPNOTSUPP;
}

int hfi_util_u32_prop_helper_prop_count(
		struct hfi_util_u32_prop_helper *prop_helper)
{
	return 0;
}

int hfi_util_u32_prop_helper_get_size(
		struct hfi_util_u32_prop_helper *prop_helper)
{
	return 0;
}

void *hfi_util_u32_prop_helper_get_payload_addr(
		struct hfi_util_u32_prop_helper *prop_helper)
{
	return NULL;
}

/* msm/sde/hfi/hfi_color_proc.c */
void hfi_setup_demura_backlight_cfg_v4(struct sde_hw_dspp *ctx,
		struct sde_hw_cp_cfg *hw_cfg)
{
}

void hfi_setup_dspp_pa_dither_v1_7(struct sde_hw_dspp *ctx, void *cfg)
{
}

void hfi_setup_dspp_spr_dither_v2(struct sde_hw_dspp *ctx, void *cfg)
{
}

void hfi_setup_ucsc_alpha_ditherv1(struct sde_hw_pipe *ctx,
		enum sde_sspp_multirect_index index, void *data)
{
}

void hfi_setup_ucsc_cscv1(struct sde_hw_pipe *ctx,
		enum sde_sspp_multirect_index index, void *data)
{
}

void hfi_setup_ucsc_gcv1(struct sde_hw_pipe *ctx,
		enum sde_sspp_multirect_index index, void *data)
{
}

void hfi_setup_ucsc_igcv1(struct sde_hw_pipe *ctx,
		enum sde_sspp_multirect_index index, void *data)
{
}

void hfi_setup_ucsc_unmultv1(struct sde_hw_pipe *ctx,
		enum sde_sspp_multirect_index index, void *data)
{
}

void hfi_sspp_setup_csc(struct sde_hw_pipe *ctx, struct sde_csc_cfg *data,
		enum msm_disp_op disp_op)
{
}

/* msm/dsi/hfi/dsi_display_hfi.c */
int dsi_display_hfi_setup_hfi(struct dsi_display *display,
		struct hfi_adapter_t *hfi_host)
{
	return -EOPNOTSUPP;
}

/* msm/dsi/hfi/dsi_hfi.c */
int dsi_hfi_host_transfer_sub(struct mipi_dsi_host *host,
		struct dsi_cmd_desc *cmd)
{
	return -EOPNOTSUPP;
}

int dsi_hfi_panel_init(struct dsi_display *display, struct dsi_panel *panel)
{
	return -EOPNOTSUPP;
}

#endif /* !CONFIG_MDSS_HFI */
