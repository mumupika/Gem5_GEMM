from m5.objects import *
from m5.objects.FuncUnit import *
from m5.objects.FuncUnitConfig import *


class MyX86O3CPU(X86O3CPU):
    def __init__(
        self,
        simd_units: int = 4,
    ):
        super().__init__()

        for iq in self.instQueues:
            for fu in iq.fuPool.FUList:
                if isinstance(fu, SIMD_Unit):
                    fu.count = simd_units
