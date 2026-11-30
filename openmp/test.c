#include <stdio.h>
#include <omp.h>

int main(void)
{
    int sum = 0;

    #pragma omp parallel for reduction(+ : sum)
    for (int i = 1; i <= 10000; i++)
    {
        sum += i;
    }

    printf("Sum = %d\n", sum);

    return 0;
}
