load(":securemsm_kernel.bzl", "define_consolidate_gki_modules")

def define_cliffs():
    define_consolidate_gki_modules(
        target = "cliffs",
        modules = [
            "smcinvoke_dlkm",
            "tz_log_dlkm",
            "hdcp_qseecom_dlkm",
            "qce50_dlkm",
            "qcedev-mod_dlkm",
            "qrng_dlkm",
            "qcrypto-msm_dlkm",
            "smmu_proxy_dlkm",
            "qseecom_dlkm",
            "tmecom-intf_dlkm",
            "seccam_test_driver",
            "hdcp2p2_test",
            "si_core_test",
            "tornado_mod",
        ],
        extra_options = [
            "CONFIG_QCOM_SMCINVOKE",
            # same si_core implementation that sun/canoe use in 6.12: the
            # smcinvoke compat path would need qseecom exports that this
            # tree builds with CONFIG_QSEECOM undefined
            "CONFIG_QCOM_SI_CORE",
            "CONFIG_QSEECOM_COMPAT",
            "CONFIG_QCOM_SI_CORE_TEST",
            # tmecom-intf is a stub without CONFIG_MSM_TMECOM_QMP, and the
            # 6.12 tz_log time-consolidation path is compiled out without
            # CONFIG_TZLOG_TIME_CONSOLIDATE.  Keep these two in sync with
            # hamoa_la (CONFIG_MSM_QMP=m already comes from the cliffs
            # defconfig).
            "CONFIG_MSM_TMECOM_QMP",
            "CONFIG_TZLOG_TIME_CONSOLIDATE",
        ],
    )
