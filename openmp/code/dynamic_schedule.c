#include <stdio.h>
#include <omp.h>

int main(void)
{
    #pragma omp parallel for schedule(dynamic, 2)
    for (int i = 0; i < 16; i++)
    {
        printf("Iteration %d executed by thread %d\n",
               i, omp_get_thread_num());
    }

    return 0;
}
