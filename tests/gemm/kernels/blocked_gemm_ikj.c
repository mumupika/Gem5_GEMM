#include <stddef.h>

#include "gemm_harness.h"

/*
    The block size should match gem5 Cache block size.
    Here we have 32x40, 32x40, 32x32 => 14336 Bytes;
    With normal settings of l1dcache => 16KiB = 16384 Bytes.
*/
static int BM = 32;
static int BN = 32;
static int BK = 40;

static inline size_t
min(size_t a, size_t b)
{
    return a < b ? a : b;
}

#if GEMM_2D
void
gemm_kernel(size_t M, size_t N, size_t K, float **A, float **B, float **C)
{
    for (size_t bi = 0; bi < M; bi += BM) {
        for (size_t bk = 0; bk < K; bk += BK) {
            for (size_t bj = 0; bj < N; bj += BN) {
                for (size_t i = bi; i < min(M, bi + BM); i++) {
                    for (size_t k = bk; k < min(K, bk + BK); k++) {
                        for (size_t j = bj; j < min(N, bj + BN); j++) {
                            C[i][j] += A[i][k] * B[k][j];
                        }
                    }
                }
            }
        }
    }
}
#else
void
gemm_kernel(size_t M, size_t N, size_t K, float *A, float *B, float *C)
{
    for (size_t bi = 0; bi < M; bi += BM) {
        for (size_t bk = 0; bk < K; bk += BK) {
            for (size_t bj = 0; bj < N; bj += BN) {
                for (size_t i = bi; i < min(M, bi + BM); i++) {
                    for (size_t k = bk; k < min(K, bk + BK); k++) {
                        for (size_t j = bj; j < min(N, bj + BN); j++) {
                            C[get_c(i, j)] += A[get_a(i, k)] * B[get_b(k, j)];
                        }
                    }
                }
            }
        }
    }
}
#endif
