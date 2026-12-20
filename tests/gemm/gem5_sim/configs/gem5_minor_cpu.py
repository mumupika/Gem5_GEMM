from m5.objects import *


class MyX86MinorCPU(X86MinorCPU):
    def __init__(
        self,
        decodeInputWidth: int = 2,
        executeInputWidth: int = 2,
        executeIssueLimit: int = 2,
        executeCommitLimit: int = 2,
    ):
        super().__init__()
        self.decodeInputWidth = decodeInputWidth
        self.executeInputWidth = executeInputWidth
        self.executeIssueLimit = executeIssueLimit
        self.executeCommitLimit = executeCommitLimit
