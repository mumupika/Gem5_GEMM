import argparse
import os

# parse arguments for programs.
parser = argparse.ArgumentParser()
kernel_opts = ["naive_gemm", "blocked_gemm"]
isa_opts = ["arm", "riscv", "x86"]

parser.add_argument(
    "--kernel", help="Choose needed binary", type=str, choices=kernel_opts
)
parser.add_argument("--isa", help="Choose isa", type=str, choices=isa_opts)
args = parser.parse_args()

# Get the kernel. Default is `naive_gemm`
kernel = "naive_gemm"
if args.kernel == "naive_gemm":
    kernel = "naive_gemm"
elif args.kernel == "blocked_gemm":
    kernel = "blocked_gemm"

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
thispath = os.path.dirname(os.path.realpath(__file__))
binary = os.path.join(
    thispath,
    "../../",
    f"build/bin/{isa}/{kernel}",
)
