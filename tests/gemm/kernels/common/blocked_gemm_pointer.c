#include <stddef.h>
#include <stdlib.h>

#include "gemm_harness.h"

/*
    Here we have 32x40, 32x40, 32x32 => 14336 Bytes;
    With normal settings of l1dcache => 16KiB = 16384 Bytes.
*/
static int BM = 32;
static int BN = 32;
static int BK = 40;

#if GEMM_2D
void
gemm_kernel(size_t M, size_t N, size_t K, float **A, float **B, float **C)
{
    for (size_t bi = 0; bi < M; bi += BM) {
        for (size_t bk = 0; bk < K; bk += BK) {
            for (size_t bj = 0; bj < N; bj += BN) {
                for (size_t i = bi; i < bi + BM; i++) {
                    float *Ai = A[i];
                    float *Ci = C[i];
                    for (size_t k = bk; k < bk + BK; k++) {
                        float *Bk = B[k];
                        float a = Ai[k];
                        for (size_t j = bj; j < bj + BN; j++) {
                            Ci[j] += a * Bk[j];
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
    LOG_ERROR("Not implemented!");
    abort();
}
#endif
