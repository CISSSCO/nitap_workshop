#include <stdio.h>
#include <omp.h>

int main(void)
{
    int sum = 0;

    #pragma omp parallel for
    for (int i = 1; i <= 1000; i++)
    {
        #pragma omp critical
        {
            sum += i;
        }
    }

    printf("Sum = %d\n", sum);

    return 0;
}
