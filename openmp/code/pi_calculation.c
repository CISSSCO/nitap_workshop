#include <stdio.h>
#include <omp.h>

#define N 100000000

int main(void)
{
    double sum = 0.0;
    double step = 1.0 / N;

    double start = omp_get_wtime();

    #pragma omp parallel for reduction(+:sum)
    for (long long i = 0; i < N; i++)
    {
        double x = (i + 0.5) * step;

        sum += 4.0 / (1.0 + x * x);
    }

    double pi = sum * step;

    double elapsed = omp_get_wtime() - start;

    printf("Calculated PI = %.15f\n", pi);
    printf("Execution Time = %f seconds\n", elapsed);

    return 0;
}
