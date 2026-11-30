#include <stdio.h>
#include <omp.h>

int main(void)
{
    int n = 16;

    #pragma omp parallel for num_threads(16)
    for (int i = 0; i < n; i++)
    {
        printf("Iteration %d executed by thread %d\n",
               i, omp_get_thread_num());
    }

    return 0;
}
