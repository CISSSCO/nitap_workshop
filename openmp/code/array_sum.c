#include <stdio.h>
#include <omp.h>

#define N 1000000

int main(void)
{
    long long serial_sum = 0;
    long long parallel_sum = 0;

    static int arr[N];

    for (int i = 0; i < N; i++)
    {
        arr[i] = i + 1;
    }

    double start = omp_get_wtime();

    for (int i = 0; i < N; i++)
    {
        serial_sum += arr[i];
    }

    double serial_time = omp_get_wtime() - start;

    start = omp_get_wtime();

    #pragma omp parallel for reduction(+:parallel_sum)
    for (int i = 0; i < N; i++)
    {
        parallel_sum += arr[i];
    }

    double parallel_time = omp_get_wtime() - start;

    printf("Serial Sum   = %lld\n", serial_sum);
    printf("Parallel Sum = %lld\n", parallel_sum);

    printf("Serial Time   = %f seconds\n", serial_time);
    printf("Parallel Time = %f seconds\n", parallel_time);

    return 0;
}
