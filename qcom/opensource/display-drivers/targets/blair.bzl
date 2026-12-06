# SPDX-License-Identifier: GPL-2.0-only
#
# blair (SM6375, Motorola malmo/fogos) display target, copied from targets/bengal.bzl.
#
# blair is an SM6xxx SoC without display processor / VM, so it does not get
# CONFIG_MDSS_HFI, CONFIG_MDSS_HFI_ADAPTER, CONFIG_DRM_SDE_VM or
# CONFIG_SMMU_PROXY (those are only enabled for the SM8xxx targets such as
# malabar).  The 6.12 display source already knows the holi display hardware
# (SDE 6.6 / SDE_HW_VER_660, DSI ctrl v2.4, DSI PHY v4.1), so only the target
# definition is needed.
#
# CONFIG_QCOM_SPEC_SYNC is left out on purpose: it pulls in
# //.../mm-drivers/sync_fence:%b_sync_fence and there is no blair sync_fence
# target in this tree.
#
# Variants come from target_variants.bzl (consolidate/perf/gki, same list as
# bengal).  Only blair_consolidate_* and blair_perf_* have a base kernel in
# //vendor/qcom/sm8850 today; blair_gki_msm_drm is generated for symmetry
# with bengal but has no blair_gki_base_kernel to build against.

load(":display_modules.bzl", "display_driver_modules")
load(":display_driver_build.bzl", "define_target_variant_modules")
load(":target_variants.bzl", "get_all_variants")

def define_blair():
    for (t, v) in get_all_variants():
        if t == "blair":
            define_target_variant_modules(
                target = t,
                variant = v,
                registry = display_driver_modules,
                modules = [
                    "msm_drm",
                ],
                config_options = [
                    "CONFIG_DRM_MSM",
                    "CONFIG_DRM_MSM_SDE",
                    "CONFIG_DRM_MSM_DSI",
                    "CONFIG_DSI_PARSER",
                    "CONFIG_DRM_MSM_REGISTER_LOGGING",
                    "CONFIG_DRM_SDE_EVTLOG_DEBUG",
                    "CONFIG_QCOM_MDSS_PLL",
                    "CONFIG_SYNC_FILE",
                    "CONFIG_THERMAL_OF",
                    "CONFIG_MSM_SDE_ROTATOR",
                    "CONFIG_MSM_SDE_ROTATOR_EVTLOG_DEBUG",
                    "CONFIG_DEBUG_FS",
                ],
            )
