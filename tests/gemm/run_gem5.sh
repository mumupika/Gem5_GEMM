#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
cd "$SCRIPT_DIR/../.." || { echo "cannot locate repo root" >&2; exit 1; }

GEM5="build/ALL/gem5.opt"
RESULTS="tests/gemm/results"
SIM="tests/gemm/gem5_sim"

run_case() {
    local name="$1"; shift
    local script="$1"; shift
    local outdir="$RESULTS/$name"
    mkdir -p "$outdir"
    "$GEM5" --outdir="$outdir" "$SIM/$script" "$@" 2>&1 \
        | tee "$outdir/log.txt"
}

run_case r1_naive_nocache           gem5_simple.py
run_case r2_naive_ikj_nocache       gem5_simple.py           --kernel naive_gemm_ikj
run_case r3_blocked_nocache         gem5_simple.py           --kernel blocked_gemm
run_case r4_naive_2lvl              gem5_two_level_simple.py
run_case r5_blocked_2lvl            gem5_two_level_simple.py --kernel blocked_gemm
run_case r6_blocked_2lvl_ikj        gem5_two_level_simple.py --kernel blocked_gemm_ikj
run_case r7_blocked_2lvl_ikj_nomin  gem5_two_level_simple.py --kernel blocked_gemm_ikj_nomin
run_case r8_blocked_pointer         gem5_two_level_simple.py --kernel blocked_gemm_pointer
run_case r9_blocked_reg             gem5_two_level_simple.py --kernel blocked_gemm_reg
