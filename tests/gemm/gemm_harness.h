#ifndef GEMM_HARNESS_H_
#define GEMM_HARNESS_H_
#include <stddef.h>
#include <stdio.h>

// Defining Kernel name.
#ifndef GEMM_KERNEL_NAME
#define GEMM_KERNEL_NAME "unknown"
#endif

// Defining data patterns.
#ifndef GEMM_2D
#define GEMM_2D 0 // Default 1-dim data.
#endif

// Data alignment.
#ifndef ALIGNMENT_SIZE
#define ALIGNMENT_SIZE 64
#endif

// Native build: without M5 hook.
#ifdef GEMM_NO_M5
#define ROI_BEGIN() ((void)0)
#define ROI_END() ((void)0)
#define SIM_EXIT() ((void)0)
#else
#include <gem5/m5ops.h>

#define ROI_BEGIN() m5_reset_stats(0, 0)
#define ROI_END() m5_dump_reset_stats(0, 0)
#define SIM_EXIT() m5_exit(0)
#endif

// Defining some important constant.
static const size_t M = 128;
static const size_t N = 128;
static const size_t K = 80;

// Remember that we need (M, K) @ (K, N) = (M, N).
#if GEMM_2D
extern float **A;
extern float **B;
extern float **C;
#else
extern float *A;
extern float *B;
extern float *C;
#endif

#define ANSI_BOLD_RED "\x1b[1;31m"
#define ANSI_BOLD_GREEN "\x1b[1;32m"
#define ANSI_BOLD_YELLOW "\x1b[1;33m"
#define ANSI_RESET "\x1b[0m"

#define LOG_INFO(fmt, ...)                                                    \
    fprintf(stderr, ANSI_BOLD_GREEN "[INFO]  " ANSI_RESET fmt "\n",           \
            ##__VA_ARGS__)
#define LOG_WARN(fmt, ...)                                                    \
    fprintf(stderr, ANSI_BOLD_YELLOW "[WARN]  " ANSI_RESET fmt "\n",          \
            ##__VA_ARGS__)
#define LOG_ERROR(fmt, ...)                                                   \
    fprintf(stderr, ANSI_BOLD_RED "[ERROR] " ANSI_RESET fmt "\n",             \
            ##__VA_ARGS__)

void matrix_alloc();
void random_init(unsigned int seed);
void reference();

#if !(GEMM_2D)
static inline size_t
get_a(size_t i, size_t k)
{
    return i * K + k;
}

static inline size_t
get_b(size_t k, size_t j)
{
    return k * N + j;
}

static inline size_t
get_c(size_t i, size_t j)
{
    return i * N + j;
}
#endif

#endif
