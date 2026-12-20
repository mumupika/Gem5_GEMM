import argparse
import os
from pathlib import Path

# parse arguments for programs.
parser = argparse.ArgumentParser()

thispath = os.path.dirname(os.path.realpath(__file__))
kernel_dir = os.path.join(thispath, "../../kernels")

kernel_opts = [p.stem for p in Path(kernel_dir).glob("*.c") if p.is_file()]
isa_opts = ["arm", "riscv", "x86"]

parser.add_argument(
    "--kernel", help="Choose needed binary", type=str, choices=kernel_opts
)
parser.add_argument("--isa", help="Choose isa", type=str, choices=isa_opts)
args = parser.parse_args()

# Get the kernel. Default is `naive_gemm`
kernel = args.kernel if args.kernel is not None else "naive_gemm"

# Get the isa. Default is `x86`
isa = "x86"
if args.isa == "x86":
    isa = "x86"
elif args.isa == "riscv":
    isa = "riscv"
elif args.isa == "arm":
    isa = "arm"

# Default to running 'hello', use the compiled ISA to find the binary
# grab the specific path to the binary
binary = os.path.join(
    thispath,
    "../../",
    f"build/bin/{isa}/{kernel}",
)
