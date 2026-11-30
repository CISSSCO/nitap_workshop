#include <stdio.h>
#include <omp.h>

int main(void)
{
    int last = -1;

    #pragma omp parallel for lastprivate(last)
    for (int i = 0; i < 10; i++)
    {
        last = i * 10;

        printf("Thread %d processes iteration %d\n",
               omp_get_thread_num(), i);
    }

    printf("Last value = %d\n", last);

    return 0;
}
