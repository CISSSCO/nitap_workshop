#include <stdio.h>
#include <omp.h>

#define STEPS 100000000

int main(void) {
    double step = 1.0 / (double)STEPS;
    double sum = 0.0; // BUG WARNING: Shared variable modified concurrently

    double t0 = omp_get_wtime();

    #pragma omp parallel for
    for (long i = 0; i < STEPS; i++) {
        double x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x); // DATA RACE HERE!
    }

    double pi = sum * step;
    double t1 = omp_get_wtime();

    printf("Calculated Pi: %.12f (Error: %.12f)\n", pi, pi - 3.141592653589793);
    printf("Elapsed time:  %.4f seconds\n", t1 - t0);
    return 0;
}
