#include <stdio.h>
#include <omp.h>

int main(void)
{
    #pragma omp parallel
    {
        printf("Thread %d is working\n",
               omp_get_thread_num());

        #pragma omp single
        {
            printf("This block executes only once. by thread %d\n", omp_get_thread_num());
        }

        printf("Thread %d continues\n",
               omp_get_thread_num());
    }

    return 0;
}
