import argparse
import os
from pathlib import Path

# parse arguments for programs.
parser = argparse.ArgumentParser()

thispath = os.path.dirname(os.path.realpath(__file__))
kernel_dir = os.path.join(thispath, "../../kernels")

# Options.
isa_opts = ["arm", "riscv", "x86"]
cpu_opts = ["timing", "minor", "o3"]
l2_rp_opts = ["TreePLRURP", "FIFORP", "RandomRP", "BRRIRP", "LRURP"]

# Add arguments for running.
parser.add_argument(
    "--kernel", help="Choose needed binary (default: naive_gemm)"
)
parser.add_argument(
    "--isa", help="Choose isa (default: x86)", type=str, choices=isa_opts
)
parser.add_argument(
    "--cpu",
    help="choose cpu core (default: timing)",
    type=str,
    choices=cpu_opts,
)
parser.add_argument("--l1-lat", help="l1 Cache latency (default: 1)", type=int)
parser.add_argument(
    "--l1-seq",
    help="l1 sequential access (default: False)",
    action="store_true",
)
parser.add_argument(
    "--l1-dc-size", help="l1 data cache size (default: 16KiB)", type=str
)
parser.add_argument(
    "--l1-ic-size", help="l1 inst cache size (default: 16KiB)", type=str
)
parser.add_argument(
    "--l2-lat", help="l2 Cache latency (default: 10)", type=int
)
parser.add_argument(
    "--l2-size", help="l2 Cache size (default: 256KiB)", type=str
)
parser.add_argument(
    "--l2-rp",
    help="l2 Cache replacement policy (default: LRURP)",
    type=str,
    choices=l2_rp_opts,
)
parser.add_argument(
    "--minor-width", help="pipelining instruction count (default: 2)", type=int
)
parser.add_argument(
    "--simd-units", help="Simd Units count (default: 4)", type=int
)
parser.add_argument(
    "--o3-width", help="Instruction count (default: 8)", type=int
)
parser.add_argument(
    "--o3-iq",
    help="Number of instruction queue entries (default: 64)",
    type=int,
)
parser.add_argument(
    "--o3-lq", help="Number of load queue entries (default: 32)", type=int
)
parser.add_argument(
    "--o3-rob",
    help="Number of reorder buffer entries (default: 192)",
    type=int,
)

args = parser.parse_args()

# Get the kernel and isa. Defaults: naive_gemm, x86.
kernel = args.kernel if args.kernel is not None else "naive_gemm"
isa = args.isa if args.isa is not None else "x86"
cpu = args.cpu if args.cpu is not None else "timing"

# Get Cache related.
l1_seq = args.l1_seq if args.l1_seq is not None else False
l1_dc_cap = args.l1_dc_size if args.l1_dc_size is not None else "16KiB"
l1_ic_cap = args.l1_ic_size if args.l1_ic_size is not None else "16KiB"
l1_lat = args.l1_lat if args.l1_lat is not None else 1
l2_lat = args.l2_lat if args.l2_lat is not None else 10
l2_cap = args.l2_size if args.l2_size is not None else "256KiB"
l2_rp = args.l2_rp if args.l2_rp is not None else "LRURP"

# Get CPU's execution configuration.
minor_width = args.minor_width if args.minor_width is not None else 2
simd_units = args.simd_units if args.simd_units is not None else 4
o3_width = args.o3_width if args.o3_width is not None else 8
o3_iq = args.o3_iq if args.o3_iq is not None else 64
o3_lq = args.o3_lq if args.o3_lq is not None else 32
o3_rob = args.o3_rob if args.o3_rob is not None else 192


# ISA-aware validation: kernels live in kernels/common and kernels/<isa>/.
kernel_opts = sorted(
    p.stem
    for pat in ("common/*.c", f"{isa}/*.c")
    for p in Path(kernel_dir).glob(pat)
    if p.is_file()
)
if kernel not in kernel_opts:
    parser.error(
        f"--kernel {kernel} is not available for --isa {isa}; available: {kernel_opts}"
    )

# Default to running 'hello', use the compiled ISA to find the binary
# grab the specific path to the binary
binary = os.path.join(
    thispath,
    "../../",
    f"build/bin/{isa}/{kernel}",
)
