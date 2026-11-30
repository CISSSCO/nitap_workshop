#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define NUM_THREADS 4
#define ITERATIONS 500000000

// 1. Slow: Array elements occupy consecutive memory in same cache line
double sum_slow[NUM_THREADS];

// 2. Fast: Padded structure guarantees each counter occupies a distinct 64-byte line
typedef struct {
    double val;
    char padding[56]; // 8 bytes double + 56 bytes padding = 64 bytes
} PaddedCounter;

PaddedCounter sum_fast[NUM_THREADS];

int main(void) {
    omp_set_num_threads(NUM_THREADS);

    // Test False Sharing
    double t0 = omp_get_wtime();
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        for (long i = 0; i < ITERATIONS; i++) {
            sum_slow[tid] += 1.0;
        }
    }
    double t_slow = omp_get_wtime() - t0;

    // Test Padded Version
    double t1 = omp_get_wtime();
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        for (long i = 0; i < ITERATIONS; i++) {
            sum_fast[tid].val += 1.0;
        }
    }
    double t_fast = omp_get_wtime() - t1;

    printf("Unpadded (False Sharing): %.4f s\n", t_slow);
    printf("Padded (No False Sharing): %.4f s\n", t_fast);
    printf("Speedup achieved:         %.2fx\n", t_slow / t_fast);
    return 0;
}
