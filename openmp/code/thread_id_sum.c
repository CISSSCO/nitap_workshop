#include <stdio.h>
#include <omp.h>

int main(void)
{
    int sum = 0;

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();

        #pragma omp critical
        {
            sum += tid;
        }
    }

    printf("Sum of thread IDs = %d\n", sum);

    return 0;
}
