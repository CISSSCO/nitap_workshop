#include <stdio.h>
#include <omp.h>

int main(void)
{
    int n = 10;
    int sum = 0;

    #pragma omp parallel for default(none) \
        shared(n) reduction(+:sum)
    for (int i = 0; i < n; i++)
    {
        sum += i;
    }

    printf("Sum = %d\n", sum);

    return 0;
}
