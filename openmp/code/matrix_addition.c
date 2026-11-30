#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 5000

int main(void)
{
    static double A[N][N];
    static double B[N][N];
    static double C[N][N];
    static double D[N][N];

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            A[i][j] = 1.0;
            B[i][j] = 1.0;
        }
    }

    double start = omp_get_wtime();

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            C[i][j] = A[i][j] + B[i][j];
        }
    }

    double serial_time = omp_get_wtime() - start;

    start = omp_get_wtime();

    #pragma omp parallel for collapse(2)
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            D[i][j] = A[i][j] + B[i][j];
        }
    }

    double parallel_time = omp_get_wtime() - start;

    printf("Serial Result   = %.2f\n", C[N-1][N-1]);
    printf("Parallel Result = %.2f\n", D[N-1][N-1]);

    printf("Serial Time   = %f seconds\n", serial_time);
    printf("Parallel Time = %f seconds\n", parallel_time);

    printf("Speedup = %f\n", serial_time / parallel_time);

    return 0;
}
