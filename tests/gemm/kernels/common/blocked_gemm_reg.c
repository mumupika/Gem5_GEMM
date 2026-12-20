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
                for (size_t i = bi; i < bi + BM; i += 4) {
                    float *Ai0 = A[i];
                    float *Ai1 = A[i + 1];
                    float *Ai2 = A[i + 2];
                    float *Ai3 = A[i + 3];
                    for (size_t j = bj; j < bj + BN; j += 4) {
                        // register 4x4 block for c.
                        float c00 = C[i][j];
                        float c01 = C[i][j + 1];
                        float c02 = C[i][j + 2];
                        float c03 = C[i][j + 3];
                        float c10 = C[i + 1][j];
                        float c11 = C[i + 1][j + 1];
                        float c12 = C[i + 1][j + 2];
                        float c13 = C[i + 1][j + 3];
                        float c20 = C[i + 2][j];
                        float c21 = C[i + 2][j + 1];
                        float c22 = C[i + 2][j + 2];
                        float c23 = C[i + 2][j + 3];
                        float c30 = C[i + 3][j];
                        float c31 = C[i + 3][j + 1];
                        float c32 = C[i + 3][j + 2];
                        float c33 = C[i + 3][j + 3];
                        for (size_t k = bk; k < bk + BK; k++) {
                            float *Bk = B[k];
                            // Calculate register block.
                            c00 += Ai0[k] * Bk[j];
                            c01 += Ai0[k] * Bk[j + 1];
                            c02 += Ai0[k] * Bk[j + 2];
                            c03 += Ai0[k] * Bk[j + 3];
                            c10 += Ai1[k] * Bk[j];
                            c11 += Ai1[k] * Bk[j + 1];
                            c12 += Ai1[k] * Bk[j + 2];
                            c13 += Ai1[k] * Bk[j + 3];
                            c20 += Ai2[k] * Bk[j];
                            c21 += Ai2[k] * Bk[j + 1];
                            c22 += Ai2[k] * Bk[j + 2];
                            c23 += Ai2[k] * Bk[j + 3];
                            c30 += Ai3[k] * Bk[j];
                            c31 += Ai3[k] * Bk[j + 1];
                            c32 += Ai3[k] * Bk[j + 2];
                            c33 += Ai3[k] * Bk[j + 3];
                        }
                        C[i][j] = c00;
                        C[i][j + 1] = c01;
                        C[i][j + 2] = c02;
                        C[i][j + 3] = c03;
                        C[i + 1][j] = c10;
                        C[i + 1][j + 1] = c11;
                        C[i + 1][j + 2] = c12;
                        C[i + 1][j + 3] = c13;
                        C[i + 2][j] = c20;
                        C[i + 2][j + 1] = c21;
                        C[i + 2][j + 2] = c22;
                        C[i + 2][j + 3] = c23;
                        C[i + 3][j] = c30;
                        C[i + 3][j + 1] = c31;
                        C[i + 3][j + 2] = c32;
                        C[i + 3][j + 3] = c33;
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
