#include <stddef.h>
#include <stdlib.h>
#include <xmmintrin.h>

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
                for (size_t i = bi; i < bi + BM; i += 4) {
                    const float *Ai0 = A[i];
                    const float *Ai1 = A[i + 1];
                    const float *Ai2 = A[i + 2];
                    const float *Ai3 = A[i + 3];
                    float *Ci0 = C[i];
                    float *Ci1 = C[i + 1];
                    float *Ci2 = C[i + 2];
                    float *Ci3 = C[i + 3];
                    for (size_t j = bj; j < bj + BN; j += 4) {
                        __m128 c0 = _mm_loadu_ps(&Ci0[j]);
                        __m128 c1 = _mm_loadu_ps(&Ci1[j]);
                        __m128 c2 = _mm_loadu_ps(&Ci2[j]);
                        __m128 c3 = _mm_loadu_ps(&Ci3[j]);
                        for (size_t k = bk; k < bk + BK; k++) {
                            __m128 bk = _mm_loadu_ps(&B[k][j]);
                            __m128 ai0 = _mm_set1_ps(Ai0[k]);
                            __m128 ai1 = _mm_set1_ps(Ai1[k]);
                            __m128 ai2 = _mm_set1_ps(Ai2[k]);
                            __m128 ai3 = _mm_set1_ps(Ai3[k]);

                            c0 = _mm_add_ps(c0, _mm_mul_ps(ai0, bk));
                            c1 = _mm_add_ps(c1, _mm_mul_ps(ai1, bk));
                            c2 = _mm_add_ps(c2, _mm_mul_ps(ai2, bk));
                            c3 = _mm_add_ps(c3, _mm_mul_ps(ai3, bk));
                        }
                        _mm_storeu_ps(&Ci0[j], c0);
                        _mm_storeu_ps(&Ci1[j], c1);
                        _mm_storeu_ps(&Ci2[j], c2);
                        _mm_storeu_ps(&Ci3[j], c3);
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
