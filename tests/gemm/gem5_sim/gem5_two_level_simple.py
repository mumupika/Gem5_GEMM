"""
SimpleTiming CPU simulation.
Usage: Make sure under gem5/ dir.

build/ALL/gem5.opt tests/gemm/gem5_sim/gem5_two_level_simple.py --kernel blocked_gemm --isa x86
"""

from configs.gem5_args import *

# import configs.
from configs.gem5_cache import *
from configs.gem5_minor_cpu import *
from configs.gem5_o3_cpu import *

# import the m5 (gem5) library created when gem5 is built
import m5

# import all of the SimObjects
from m5.objects import *

# create the system we are going to simulate
system = System()

# Set the clock frequency of the system (and all of its children)
system.clk_domain = SrcClockDomain()
system.clk_domain.clock = "3GHz"
system.clk_domain.voltage_domain = VoltageDomain()

# Set up the system
system.mem_mode = "timing"  # Use timing accesses
system.mem_ranges = [AddrRange("512MiB")]  # Create an address range

# Create a simple CPU
if cpu == "timing":
    system.cpu = X86TimingSimpleCPU()
elif cpu == "minor":
    system.cpu = MyX86MinorCPU(
        decodeInputWidth=minor_width,
        executeInputWidth=minor_width,
        executeIssueLimit=minor_width,
        executeCommitLimit=minor_width,
    )
else:
    system.cpu = MyX86O3CPU(
        simd_units=simd_units,
        width=o3_width,
        iq_entries=o3_iq,
        lq_entries=o3_lq,
        rob_entries=o3_rob,
    )

# Create 2 level Cache hierarchy here.
l1_ic = L1ICache(
    size=l1_ic_cap,
    assoc=8,
    tag_latency=l1_lat,
    data_latency=l1_lat,
    response_latency=1,
    mshrs=16,
    tgts_per_mshr=20,
    writeback_clean=True,
    sequential_access=l1_seq,
)
l1_dc = L1DCache(
    size=l1_dc_cap,
    assoc=8,
    tag_latency=l1_lat,
    data_latency=l1_lat,
    response_latency=1,
    mshrs=16,
    tgts_per_mshr=20,
    writeback_clean=False,
    sequential_access=l1_seq,
)
l2c = L2Cache(
    size=l2_cap,
    assoc=16,
    tag_latency=l2_lat,
    data_latency=l2_lat,
    response_latency=1,
    mshrs=20,
    tgts_per_mshr=12,
    writeback_clean=False,
    replacement_policy=l2_rp,
)

# Create a memory bus
system.membus = SystemXBar()

# Connect Cache hierarchy to cpu.
system.cpu.addTwoLevelCacheHierarchy(ic=l1_ic, dc=l1_dc, l2c=l2c)

# create the interrupt controller for the CPU
system.cpu.createInterruptController()
system.cpu.interrupts[0].pio = system.membus.mem_side_ports
system.cpu.interrupts[0].int_requestor = system.membus.cpu_side_ports
system.cpu.interrupts[0].int_responder = system.membus.mem_side_ports

# Connect the l2Cache down to the membus
system.cpu.l2cache.mem_side = system.membus.cpu_side_ports
system.system_port = system.membus.cpu_side_ports

# Create a DDR4 memory controller
system.mem_ctrl = MemCtrl()
system.mem_ctrl.dram = DDR4_2400_8x8()
system.mem_ctrl.dram.range = system.mem_ranges[0]
system.mem_ctrl.port = system.membus.mem_side_ports

system.workload = SEWorkload.init_compatible(binary)

# Create a process for a simple "Hello World" application
process = Process()
# Set the command
# cmd is a list which begins with the executable (like argv)
process.cmd = [binary, "--check", "1"]
# Set the cpu to use the process as its workload and create thread contexts
system.cpu.workload = process
system.cpu.createThreads()

# set up the root SimObject and start the simulation
root = Root(full_system=False, system=system)
# instantiate all of the objects we've created above
m5.instantiate()

print(f"Beginning simulation!")
exit_event = m5.simulate()
print(f"Exiting @ tick {m5.curTick()} because {exit_event.getCause()}")
