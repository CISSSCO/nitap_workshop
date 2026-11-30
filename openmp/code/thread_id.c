#include <stdio.h>
#include <omp.h>

int main(void)
{
    #pragma omp parallel
    {
        int tid = omp_get_thread_num();
        int total = omp_get_num_threads();

        if(tid == 2){
            printf("Thread ID: %d, Total Threads: %d\n",
                   tid, total);
        }
    }

    return 0;
}
