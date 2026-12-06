# SPDX-License-Identifier: GPL-2.0-only
#
# blair (SM6375, Motorola malmo/fogos) dataipa target, derived from the
# malabar/bengal DDK definitions in define_modules.bzl.
#
# The stock blair DT describes the IPA block as:
#
#     ipa_hw: qcom,ipa@0x5800000 {
#             compatible = "qcom,ipa";
#             qcom,ipa-hw-ver = <20>;   /* IPA_HW_v4_11, not 3.5.1 */
#             ...
#     };
#
# so it is served by the IPA3/GSI driver in this techpack (ipa_get_gsi_ver()
# maps IPA_HW_v4_11 to GSI_VER_2_11) and uses config/blair_GKI.conf, not the
# "ipav4" variant.
#
# Only the "perf" variant is registered: //vendor/qcom/sm8850 provides a
# blair_perf_base_kernel, while blair_consolidate/ blair_gki have no base
# kernel in this tree.

load(":define_modules.bzl", "define_modules")
load(":target_variants.bzl", "get_blair_variants")

def define_blair():
    for target, variant in get_blair_variants():
        define_modules(target = target, variant = variant)
