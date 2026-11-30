#include <stdio.h>
#include <omp.h>

int main(void)
{
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();

        printf("Thread %d: Stage 1\n", tid);

        #pragma omp barrier

        printf("Thread %d: Stage 2\n", tid);
    }

    return 0;
}
