from m5.objects import *
from m5.objects.FuncUnit import *
from m5.objects.FuncUnitConfig import *


class MyX86O3CPU(X86O3CPU):
    def __init__(
        self,
        simd_units: int = 4,
        width: int = 8,
        iq_entries: int = 64,
        lq_entries: int = 32,
        rob_entries: int = 192,
    ):
        super().__init__()

        self.fetchWidth = width
        self.decodeWidth = width
        self.renameWidth = width
        self.dispatchWidth = width
        self.issueWidth = width
        self.wbWidth = width
        self.commitWidth = width

        self.LQEntries = lq_entries
        self.numROBEntries = rob_entries

        for iq in self.instQueues:
            iq.numEntries = iq_entries
            for fu in iq.fuPool.FUList:
                if isinstance(fu, SIMD_Unit):
                    fu.count = simd_units
