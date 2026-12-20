#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gemm_harness.h"

#if GEMM_2D
float **A, **B, **C;
#else
float *A, *B, *C;
#endif

/**
 * @brief Get the size floor to alignment.
 *
 * @param num element counts.
 * @param size element size.
 * @return size_t total floor up size.
 */
static inline size_t
get_aligned_size(size_t num, size_t size)
{
    return (((num * size) + (ALIGNMENT_SIZE - 1)) &
            ~(size_t)(ALIGNMENT_SIZE - 1));
}

void
matrix_alloc()
{
#if GEMM_2D
    A = (float **)calloc(M, sizeof(float *));
    for (size_t i = 0; i < M; i++) {
        A[i] = (float *)malloc(sizeof(float) * K);
    }

    B = (float **)calloc(K, sizeof(float *));
    for (size_t i = 0; i < K; i++) {
        B[i] = (float *)calloc(N, sizeof(float));
    }

    C = (float **)calloc(M, sizeof(float *));
    for (size_t i = 0; i < M; i++) {
        C[i] = (float *)calloc(N, sizeof(float));
    }
#else
    size_t A_size = get_aligned_size(M * K, sizeof(float));
    size_t B_size = get_aligned_size(K * N, sizeof(float));
    size_t C_size = get_aligned_size(M * N, sizeof(float));

    A = (float *)aligned_alloc(ALIGNMENT_SIZE, A_size);
    B = (float *)aligned_alloc(ALIGNMENT_SIZE, B_size);
    C = (float *)aligned_alloc(ALIGNMENT_SIZE, C_size);

    memset(A, 0, A_size);
    memset(B, 0, B_size);
    memset(C, 0, C_size);
#endif
}

void
random_init(unsigned int seed)
{
#if GEMM_2D
    srand(seed);
    for (size_t i = 0; i < M; i++) {
        for (size_t k = 0; k < K; k++) {
            A[i][k] = 2.0f * ((float)rand() / (float)RAND_MAX) - 1.0f;
        }
    }

    for (size_t k = 0; k < K; k++) {
        for (size_t j = 0; j < N; j++) {
            B[k][j] = 2.0f * ((float)rand() / (float)RAND_MAX) - 1.0f;
        }
    }
#else
    srand(seed);
    for (size_t i = 0; i < M; i++) {
        for (size_t k = 0; k < K; k++) {
            A[get_a(i, k)] = 2.0f * ((float)rand() / (float)RAND_MAX) - 1.0f;
        }
    }

    for (size_t k = 0; k < K; k++) {
        for (size_t j = 0; j < N; j++) {
            B[get_b(k, j)] = 2.0f * ((float)rand() / (float)RAND_MAX) - 1.0f;
        }
    }
#endif
}

void
reference()
{
    int flag = 0;
#if GEMM_2D
    for (size_t i = 0; i < M; i++) {
        for (size_t j = 0; j < N; j++) {
            double sum = 0.0;
            for (size_t k = 0; k < K; k++) {
                sum += (double)(A[i][k] * B[k][j]);
            }
            if (fabs(sum - C[i][j]) > 1e-3) {
                LOG_ERROR("(%zu, %zu) mismatched. \n\t expected: %f; got: %f",
                          i, j, sum, C[i][j]);
                flag = 1;
            }
        }
    }
#else
    for (size_t i = 0; i < M; i++) {
        for (size_t j = 0; j < N; j++) {
            double sum = 0.0;
            for (size_t k = 0; k < K; k++) {
                sum += (double)(A[get_a(i, k)] * B[get_b(k, j)]);
            }
            if (fabs(sum - C[get_c(i, j)]) > 1e-3) {
                LOG_ERROR("(%zu, %zu) mismatched. \n\t expected: %f; got: %f",
                          i, j, sum, C[get_c(i, j)]);
                flag = 1;
            }
        }
    }
#endif
    if (!flag) {
        LOG_INFO("SUCCESSFULLY PASSED.");
    } else {
        LOG_ERROR("Mismatch founded.");
    }
}
