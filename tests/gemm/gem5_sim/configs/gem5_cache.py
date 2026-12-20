from m5.objects import *
from m5.objects.ReplacementPolicies import *


class L1ICache(Cache):
    """
    A simple L1 instruction cache with default values.

    If the cache does not have a downstream cache or the downstream cache
    is mostly inclusive as usual, ``writeback_clean`` should be set to ``False``.
    """

    def __init__(
        self,
        size: str,
        assoc: int = 8,
        tag_latency: int = 1,
        data_latency: int = 1,
        response_latency: int = 1,
        mshrs: int = 16,
        tgts_per_mshr: int = 20,
        writeback_clean: bool = True,
        sequential_access: bool = False,
        PrefetcherCls: type[BasePrefetcher] = None,
    ):
        super().__init__()
        self.size = size
        self.assoc = assoc
        self.tag_latency = tag_latency
        self.data_latency = data_latency
        self.response_latency = response_latency
        self.mshrs = mshrs
        self.tgts_per_mshr = tgts_per_mshr
        self.writeback_clean = writeback_clean
        self.sequential_access = sequential_access
        if PrefetcherCls is not None:
            self.prefetcher = PrefetcherCls()


class L1DCache(Cache):
    """
    A simple L1 data cache with default values.

    If the cache has a mostly exclusive downstream cache, ``writeback_clean``
    should be set to ``True``.
    """

    def __init__(
        self,
        size: str,
        assoc: int = 8,
        tag_latency: int = 1,
        data_latency: int = 1,
        response_latency: int = 1,
        mshrs: int = 16,
        tgts_per_mshr: int = 20,
        writeback_clean: bool = False,
        sequential_access: bool = False,
        PrefetcherCls: type[BasePrefetcher] = None,
    ):
        super().__init__()
        self.size = size
        self.assoc = assoc
        self.tag_latency = tag_latency
        self.data_latency = data_latency
        self.response_latency = response_latency
        self.mshrs = mshrs
        self.tgts_per_mshr = tgts_per_mshr
        self.writeback_clean = writeback_clean
        self.sequential_access = sequential_access
        if PrefetcherCls is not None:
            self.prefetcher = PrefetcherCls()


class L2Cache(Cache):
    """
    A simple L2 Cache with default values.
    """

    def __init__(
        self,
        size: str,
        assoc: int = 16,
        tag_latency: int = 10,
        data_latency: int = 10,
        response_latency: int = 1,
        mshrs: int = 20,
        tgts_per_mshr: int = 12,
        writeback_clean: bool = False,
        clusivity: Clusivity = "mostly_incl",
        replacement_policy: str = "LRURP",
        PrefetcherCls: type[BasePrefetcher] = None,
    ):
        super().__init__()
        self.size = size
        self.assoc = assoc
        self.tag_latency = tag_latency
        self.data_latency = data_latency
        self.response_latency = response_latency
        self.mshrs = mshrs
        self.tgts_per_mshr = tgts_per_mshr
        self.writeback_clean = writeback_clean
        self.clusivity = clusivity
        if replacement_policy == "TreePLRURP":
            self.replacement_policy = TreePLRURP()
        elif replacement_policy == "FIFORP":
            self.replacement_policy = FIFORP()
        elif replacement_policy == "RandomRP":
            self.replacement_policy = RandomRP()
        elif replacement_policy == "BRRIRP":
            self.replacement_policy = BRRIPRP()
        else:
            self.replacement_policy = LRURP()
        if PrefetcherCls is not None:
            self.prefetcher = PrefetcherCls()
