# Usage:
#   make harness        # cross compile.
#   make native         # native compile.
#   make clean
#
# files:
#   gemm.c            main + param + ROI call
#   gemm_harness.c    matrix_alloc / random_init / reference
#   gemm_harness.h    macros + logs
#   kernels/<名>.c    gemm_kernel (kernels)

# ---- gem5 source tree: m5ops headers and assembly ----
GEM5  := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))/../..
M5INC := $(GEM5)/include
M5ABI := $(GEM5)/util/m5/src/abi

BUILD_DIR := build
BIN := $(BUILD_DIR)/bin
OBJ := $(BUILD_DIR)/obj

# ---- compilers ----
CC_x86   := x86_64-linux-gnu-gcc
CC_arm   := aarch64-linux-gnu-gcc
CC_riscv := riscv64-linux-gnu-gcc

# ---- compile flags ----
HARNESS_FLAGS := -O2 -g -Wall -Wextra -I. -I$(M5INC) -std=c11
KERNEL_FLAGS  := -g -Wall -Wextra -I. -I$(M5INC) -std=c11
LINK_FLAGS    := -static -no-pie

# ---- specified kernel flags ----
KFLAGS_naive_gemm_o2 := -O2 -fno-tree-vectorize
KFLAGS_naive_gemm_o3 := -O3 -fno-fast-math
KFLAGS_blocked_gemm_reg_o2 := -O2
KFLAGS_blocked_gemm_sse_o2 := -O2
KFLAGS_blocked_gemm_sse_16_o2 := -O2

# ---- march flags ----
ARCH_x86   := -march=x86-64
ARCH_arm   :=
ARCH_riscv := -march=rv64gc

# ---- m5ops asm ----
M5OP_arm   := arm64
M5OP_x86   := x86
M5OP_riscv := riscv

# ---- kernels ----
COMMON_KERNELS := $(sort $(basename $(notdir $(wildcard kernels/common/*.c))))
ARM_KERNELS    := $(COMMON_KERNELS) $(sort $(basename $(notdir $(wildcard kernels/arm/*.c))))
X86_KERNELS    := $(COMMON_KERNELS) $(sort $(basename $(notdir $(wildcard kernels/x86/*.c))))
NATIVE_KERNELS := $(COMMON_KERNELS) $(sort $(basename $(notdir $(wildcard kernels/x86/*.c))))

# ---- per kernel options ----
# KFLAGS_naive_gemm := -O0
# JAGGED_naive_gemm := 1      # (-DGEMM_2D=1)

.PHONY: all harness native clean
all: harness native

# ===== m5ops asm =====
$(OBJ)/arm/m5op.o: $(M5ABI)/$(M5OP_arm)/m5op.S
	@mkdir -p $(@D)
	$(CC_arm) -c -I$(M5INC) $< -o $@

$(OBJ)/x86/m5op.o: $(M5ABI)/$(M5OP_x86)/m5op.S
	@mkdir -p $(@D)
	$(CC_x86) -c -I$(M5INC) $< -o $@

$(OBJ)/riscv/m5op.o: $(M5ABI)/$(M5OP_riscv)/m5op.S
	@mkdir -p $(@D)
	$(CC_riscv) -c -I$(M5INC) $< -o $@

# ===== kernel templates: $(1)=arch, $(2)=compiler, $(3) source/arch =====
define KERNEL_RULE
$(BIN)/$(1)/%: $(3)/%.c gemm.c gemm_harness.c gemm_harness.h Makefile $$(OBJ)/$(1)/m5op.o
	@mkdir -p $$(@D) $(OBJ)/$(1)
	$(2) $$(HARNESS_FLAGS) $$(ARCH_$(1)) -DGEMM_KERNEL_NAME='"$$*"' \
	    $$(if $$(JAGGED_$$*),-DGEMM_2D=1) -c gemm.c -o $(OBJ)/$(1)/$$*.main.o
	$(2) $$(HARNESS_FLAGS) $$(ARCH_$(1)) -DGEMM_KERNEL_NAME='"$$*"' \
	    $$(if $$(JAGGED_$$*),-DGEMM_2D=1) -c gemm_harness.c -o $(OBJ)/$(1)/$$*.harness.o
	$(2) $$(KERNEL_FLAGS) $$(ARCH_$(1)) $$(or $$(KFLAGS_$$*),-O0) \
	    $$(if $$(JAGGED_$$*),-DGEMM_2D=1) -c $(3)/$$*.c -o $(OBJ)/$(1)/$$*.kernel.o
	$(2) $$(LINK_FLAGS) $(OBJ)/$(1)/$$*.main.o $(OBJ)/$(1)/$$*.harness.o \
	    $(OBJ)/$(1)/$$*.kernel.o $(OBJ)/$(1)/m5op.o -lm -o $$@
endef
$(eval $(call KERNEL_RULE,arm,$(CC_arm),kernels/common))
$(eval $(call KERNEL_RULE,arm,$(CC_arm),kernels/arm))
$(eval $(call KERNEL_RULE,x86,$(CC_x86),kernels/common))
$(eval $(call KERNEL_RULE,x86,$(CC_x86),kernels/x86))
$(eval $(call KERNEL_RULE,riscv,$(CC_riscv),kernels/common))

harness: $(addprefix $(BIN)/arm/,$(ARM_KERNELS)) \
         $(addprefix $(BIN)/x86/,$(X86_KERNELS)) \
         $(addprefix $(BIN)/riscv/,$(RISCV_KERNELS))

# ===== native without M5 =====
define NATIVE_RULE   # $(1)=kernel dir
$(BIN)/native/%: $(1)/%.c gemm.c gemm_harness.c gemm_harness.h Makefile
	@mkdir -p $$(@D) $(OBJ)/native
	gcc $$(HARNESS_FLAGS) -DGEMM_NO_M5 -DGEMM_KERNEL_NAME='"$$*"' \
	    $$(if $$(JAGGED_$$*),-DGEMM_2D=1) -c gemm.c -o $(OBJ)/native/$$*.main.o
	gcc $$(HARNESS_FLAGS) -DGEMM_NO_M5 -DGEMM_KERNEL_NAME='"$$*"' \
	    $$(if $$(JAGGED_$$*),-DGEMM_2D=1) -c gemm_harness.c -o $(OBJ)/native/$$*.harness.o
	gcc $$(KERNEL_FLAGS) -DGEMM_NO_M5 $$(or $$(KFLAGS_$$*),-O0) \
	    $$(if $$(JAGGED_$$*),-DGEMM_2D=1) -c $(1)/$$*.c -o $(OBJ)/native/$$*.kernel.o
	gcc $(OBJ)/native/$$*.main.o $(OBJ)/native/$$*.harness.o $(OBJ)/native/$$*.kernel.o -lm -o $$@
endef
$(eval $(call NATIVE_RULE,kernels/common))
$(eval $(call NATIVE_RULE,kernels/x86))		# Change with your native isa!

native: $(addprefix $(BIN)/native/,$(NATIVE_KERNELS))

clean:
	rm -rf $(BUILD_DIR)
