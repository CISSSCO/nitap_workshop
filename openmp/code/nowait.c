#include <stdio.h>
#include <omp.h>

int main(void)
{
    #pragma omp parallel
    {
        #pragma omp for nowait
        for (int i = 0; i < 8; i++)
        {
            printf("Loop iteration %d by thread %d\n",
                   i, omp_get_thread_num());
        }

        printf("Thread %d continues\n",
               omp_get_thread_num());
    }

    return 0;
}
