#include <stdio.h>
#include <omp.h>

#define N 100000

int is_prime(int n)
{
    if (n < 2)
        return 0;

    for (int i = 2; i <= n / i; i++)
    {
        if (n % i == 0)
            return 0;
    }

    return 1;
}

int main(void)
{
    int count = 0;

    double start = omp_get_wtime();

    #pragma omp parallel for reduction(+:count)
    for (int i = 2; i <= N; i++)
    {
        if (is_prime(i))
        {
            count++;
        }
    }

    double elapsed = omp_get_wtime() - start;

    printf("Prime numbers between 1 and %d: %d\n",
           N, count);

    printf("Execution Time: %f seconds\n", elapsed);

    return 0;
}
