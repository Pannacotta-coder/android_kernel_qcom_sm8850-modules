load(":repo_paths.bzl", "modules_label", "soc_label")
load(":eva_module_build.bzl", "create_module_registry", "define_consolidate_gki_perf_modules")

# SM8635 (ctwo). The 6.12 EVA driver only works with HFI v2 (sun/canoe):
# with pineapple's HFI v1 the common code uses commands, messages and
# registers that the cliffs firmware does not have. cliffs therefore builds
# the msm-6.1 EVA driver from Motorola's tree (msm-cliffs/, which already
# supports "qcom,cliffs-cvp" and carries Moto's buffer fixes), adapted to
# the 6.12 kernel API, with its own (6.1) UAPI header so the stock camera
# HAL keeps working.
eva_cliffs_modules = create_module_registry([":eva_cliffs_headers"])

eva_cliffs_modules.register(
    name = "msm-eva",
    path = "msm-cliffs",
    srcs = [
        "eva/cvp.c",
        "eva/cvp_core_hfi.c",
        "eva/cvp_dump.c",
        "eva/cvp_fw_load.c",
        "eva/cvp_hfi.c",
        "eva/cvp_power.c",
        "eva/cvp_smem.c",
        "eva/hfi_packetization.c",
        "eva/hfi_response_handler.c",
        "eva/msm_cvp.c",
        "eva/msm_cvp_buf.c",
        "eva/msm_cvp_clocks.c",
        "eva/msm_cvp_common.c",
        "eva/msm_cvp_core.c",
        "eva/msm_cvp_debug.c",
        "eva/msm_cvp_dsp.c",
        "eva/msm_cvp_ioctl.c",
        "eva/msm_cvp_platform.c",
        "eva/msm_cvp_res_parse.c",
        "eva/msm_cvp_synx.c",
        "eva/vm/cvp_vm_main.c",
        "eva/vm/cvp_vm_msgq.c",
        "eva/vm/cvp_vm_resource.c",
    ],
    # mem_buf_lend() lives in mem_buf.ko; the gunyah/llcc/mdt/scm deps come
    # from define_target_variant_modules().
    deps = [
        soc_label("%b/drivers/soc/qcom/mem_buf/mem_buf"),
    ],
    config_deps = {
        "TARGET_SYNX_ENABLE": [
            modules_label("qcom/opensource/synx-kernel:synx_headers"),
            modules_label("qcom/opensource/synx-kernel:%b_modules"),
        ],
        "TARGET_DSP_ENABLE": [
            modules_label("qcom/opensource/dsp-kernel:%b_frpc-adsprpc"),
        ],
        "TARGET_MMRM_ENABLE": [
            modules_label("qcom/opensource/mmrm-driver:%b_mmrm_driver"),
        ],
    },
)

def define_cliffs():
    define_consolidate_gki_perf_modules(
        target = "cliffs",
        registry = eva_cliffs_modules,
        modules = [
            "msm-eva",
        ],
        config_options = [
            "TARGET_SYNX_ENABLE",
            "TARGET_DSP_ENABLE",
            "TARGET_MMRM_ENABLE",
            "CONFIG_EVA_PINEAPPLE",
            "CVP_CONFIG_SYNX_V2",
            "CONFIG_MSM_MMRM",
        ],
    )
