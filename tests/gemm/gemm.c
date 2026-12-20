#include <errno.h>
#include <getopt.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gemm_harness.h"

#if GEMM_2D
extern void gemm_kernel(size_t M, size_t N, size_t K, float **A, float **B,
                        float **C);
#else
extern void gemm_kernel(size_t M, size_t N, size_t K, float *A, float *B,
                        float *C);
#endif

int
main(int argc, char *argv[])
{
    int c;

    int check = 1;
    unsigned int seed = 42;

    static struct option long_options[] = {
        {"check", required_argument, NULL, 0},
        {"seed", required_argument, NULL, 0},
        {"kernel", required_argument, NULL, 0},
        {0, 0, 0, 0}};

    while (1) {
        int option_index = 0;
        c = getopt_long(argc, argv, "", long_options, &option_index);
        if (c == -1) {
            break;
        }

        switch (c) {
            case 0:
                if (strcmp(long_options[option_index].name, "check") == 0) {
                    char *end;
                    errno = 0;
                    long v = strtol(optarg, &end, 10);
                    if (errno != 0 || *end != '\0' || (v != 0 && v != 1)) {
                        LOG_ERROR(
                            "invalid --check value: '%s' (expect 0 or 1)\n",
                            optarg);
                        return 1;
                    }
                    check = (int)v;
                } else if (strcmp(long_options[option_index].name, "seed") ==
                           0) {
                    char *end;
                    errno = 0;
                    unsigned long v =
                        strtoul(optarg, &end, 0); /* base 0 支持 0x 前缀 */
                    if (errno != 0 || *end != '\0') {
                        LOG_ERROR("invalid --seed value: '%s'\n", optarg);
                        return 1;
                    }
                    seed = (unsigned int)v;
                }
                break;

            case '?':
                return 1;

            default:
                LOG_ERROR("unexpected return code: %d\n", c);
                return 1;
        }
    }

    matrix_alloc();
    random_init(seed);

    ROI_BEGIN();
    gemm_kernel(M, N, K, A, B, C);
    ROI_END();

    double c_sum = 0;
    for (size_t i = 0; i < M; i++) {
        for (size_t j = 0; j < N; j++) {
#if GEMM_2D
            c_sum += C[i][j];
#else
            c_sum += C[get_c(i, j)];
#endif
        }
    }
    LOG_INFO("Kernel: %s, C_sum = %f", GEMM_KERNEL_NAME, c_sum);

    if (check) {
        reference();
    }

    fflush(stdout);
    SIM_EXIT();
    return 0;
}
