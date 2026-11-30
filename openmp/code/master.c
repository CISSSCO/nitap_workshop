#include <stdio.h>
#include <omp.h>

int main(void)
{
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();

        #pragma omp master
        {
            printf("Master thread is executing.\n");
            printf("Master thread ID: %d\n", tid);
        }

        printf("Thread %d is continuing.\n", tid);
    }

    return 0;
}
