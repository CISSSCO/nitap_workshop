#include <stdio.h>
#include <omp.h>

#define STEPS 100000000

int main(void) {
    double step = 1.0 / (double)STEPS;
    double sum = 0.0;

    double t0 = omp_get_wtime();

    #pragma omp parallel for default(none) shared(step) reduction(+:sum)
    for (long i = 0; i < STEPS; i++) {
        double x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }

    double pi = sum * step;
    double t1 = omp_get_wtime();

    printf("[Fixed] Pi: %.14f (Error: %.14f)\n", pi, pi - 3.141592653589793);
    printf("Elapsed time: %.5f seconds\n", t1 - t0);
    return 0;
}
