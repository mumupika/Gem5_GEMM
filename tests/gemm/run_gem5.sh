#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
cd "$SCRIPT_DIR/../.." || { echo "cannot locate repo root" >&2; exit 1; }

GEM5="build/ALL/gem5.opt"
RESULTS="tests/gemm/results"
SIM="tests/gemm/gem5_sim"
ISA="x86"

run_case() {
    local name="$1"; shift
    local script="$1"; shift
    local outdir="$RESULTS/$name"
    mkdir -p "$outdir"
    "$GEM5" --outdir="$outdir" "$SIM/$script" --isa "$ISA" "$@" 2>&1 \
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
run_case r10_blocked_sse            gem5_two_level_simple.py --kernel blocked_gemm_sse
run_case r11_naive_o2_2lvl          gem5_two_level_simple.py --kernel naive_gemm_o2
run_case r12_naive_o3_2lvl          gem5_two_level_simple.py --kernel naive_gemm_o3
run_case r13_blocked_reg_o2         gem5_two_level_simple.py --kernel blocked_gemm_reg_o2
run_case r14_blocked_sse_o2         gem5_two_level_simple.py --kernel blocked_gemm_sse_o2
run_case r15_blocked_sse_16         gem5_two_level_simple.py --kernel blocked_gemm_sse_16
run_case r16_blocked_sse_16_o2      gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2
run_case r17_h4_l1lat2              gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --l1-lat 2
run_case r17_p1_l1seq               gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu timing --l1-seq
run_case r17_p2_l1seq_lat           gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu timing --l1-seq --l1-lat 2
run_case r18_h4_l1lat3              gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --l1-lat 3
run_case r19_h4_l2lat20             gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --l2-lat 20
run_case r20_h4_l1l2                gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --l1-lat 3 --l2-lat 20
run_case r21_h3_l2_128              gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --l2-size 128KiB
run_case r21_p1_l2_rp               gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --l2-size 128KiB --l2-rp TreePLRURP
run_case r21_p2_l2_rp               gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --l2-size 128KiB --l2-rp FIFORP
run_case r21_p3_l2_rp               gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --l2-size 128KiB --l2-rp RandomRP
run_case r21_p4_l2_rp               gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --l2-size 128KiB --l2-rp BRRIRP
run_case r22_i1_minor2              gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu minor
run_case r23_i1_minor1              gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu minor --minor-width 1
run_case r24_i1_minor4              gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu minor --minor-width 4
run_case r25_i1_o3                  gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu o3
run_case r26_o3_simdfu8             gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu o3 --simd-units 8
run_case r27_o3_width4              gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu o3 --o3-width 4
run_case r28_o3_iq32                gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu o3 --o3-iq 32
run_case r29_o3_lq16                gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu o3 --o3-lq 16
run_case r30_o3_rob96               gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu o3 --o3-rob 96
run_case r31_o3_iq128               gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu o3 --o3-iq 128
run_case r32_o3_iq128_lq64          gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu o3 --o3-iq 128 --o3-lq 64
run_case r33_o3_iq128_lq64_rob256   gem5_two_level_simple.py --kernel blocked_gemm_sse_16_o2 --cpu o3 --o3-iq 128 --o3-lq 64 --o3-rob 256
