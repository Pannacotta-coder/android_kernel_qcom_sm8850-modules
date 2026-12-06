targets = [
    # keep sorted
    "bengal",
    "canoe",
    "chora",
    "diwali",
    "gen3auto",
    "lahaina",
    "malabar",
    "monaco",
    "seraph",
    "seraphvxr",
    "sun",
    "waipio",
    "vienna",
]

la_variants = [
    # keep sorted
    "consolidate",
    "perf",
]

# blair (SM6375) is registered separately (see build/blair.bzl): it is not a
# generic LA target here because it only has a "perf" base kernel in
# //vendor/qcom/sm8850 and needs its own defconfig (config/blair_GKI.conf).
blair_variants = [
    "perf",
]

le_targets = [
    # keep sorted
    "sun-allyes",
]

le_variants = [
    # keep sorted
    "perf-defconfig",
]

vm_types = [
    "tuivm",
    "oemvm",
]

vm_target_bases = [
    "sun",
    "canoe",
    "lahaina",
    "bengal",
]

vm_targets = ["{}-{}".format(t, vt) for t in vm_target_bases for vt in vm_types]

vm_variants = [
    # keep sorted
    "debug-defconfig",
    "defconfig",
]

def get_all_la_variants():
    return [(t, v) for t in targets for v in la_variants]

def get_all_le_variants():
    return [(t, v) for t in le_targets for v in le_variants]

def get_blair_variants():
    return [("blair", v) for v in blair_variants]

def get_all_vm_variants():
    return [(t, v) for t in vm_targets for v in vm_variants]

def get_all_non_la_variants():
    return get_all_le_variants() + get_all_vm_variants()

def get_all_variants():
    return get_all_la_variants() + get_all_le_variants() + get_all_vm_variants()
