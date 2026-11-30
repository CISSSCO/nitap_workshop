#include <stdio.h>
#include <omp.h>

int main(void)
{
    #pragma omp parallel sections
    {
        #pragma omp section
        {
            printf("Matrix addition: Thread %d\n",
                   omp_get_thread_num());
        }

        #pragma omp section
        {
            printf("Matrix multiplication: Thread %d\n",
                   omp_get_thread_num());
        }

        #pragma omp section
        {
            printf("Array processing: Thread %d\n",
                   omp_get_thread_num());
        }

        #pragma omp section
        {
            printf("Data analysis: Thread %d\n",
                   omp_get_thread_num());
        }
    }

    return 0;
}
