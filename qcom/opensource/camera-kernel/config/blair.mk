# SPDX-License-Identifier: GPL-2.0-only
# Settings for compiling blair (SM6375) camera architecture
#
# blair is the holi/bengal camera SS: camss top + CSID530/TFE530 + OPE,
# 4x CSIPHY v1.2.1, one CCI.  Its stock vendor config (blaircamera.conf in
# the 5.4 tree) enables exactly ISP + OPE + TFE + SENSOR.  There is no
# camcc-blair: every camera clock (gcc_camss_*) lives in the blair GCC.

# Localized KCONFIG settings
CONFIG_SPECTRA_ISP := y
CONFIG_SPECTRA_OPE := y
CONFIG_SPECTRA_TFE := y
CONFIG_SPECTRA_SENSOR := y

# Flags to pass into C preprocessor
ccflags-y += -DCONFIG_SPECTRA_ISP=1
ccflags-y += -DCONFIG_SPECTRA_OPE=1
ccflags-y += -DCONFIG_SPECTRA_TFE=1
ccflags-y += -DCONFIG_SPECTRA_SENSOR=1
