#include <stdio.h>
#include <omp.h>

int main(void)
{
    int x = 100;

    #pragma omp parallel firstprivate(x)
    {
        x += omp_get_thread_num();

        printf("Thread %d: x = %d\n",
               omp_get_thread_num(), x);
    }

    printf("Original x = %d\n", x);

    return 0;
}
