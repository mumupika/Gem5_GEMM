import argparse
import os
from pathlib import Path

# parse arguments for programs.
parser = argparse.ArgumentParser()

thispath = os.path.dirname(os.path.realpath(__file__))
kernel_dir = os.path.join(thispath, "../../kernels")

isa_opts = ["arm", "riscv", "x86"]

parser.add_argument(
    "--kernel", help="Choose needed binary (default: naive_gemm)"
)
parser.add_argument("--isa", help="Choose isa", type=str, choices=isa_opts)
args = parser.parse_args()

# Get the kernel and isa. Defaults: naive_gemm, x86.
kernel = args.kernel if args.kernel is not None else "naive_gemm"
isa = args.isa if args.isa is not None else "x86"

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
