#include <stdio.h>
#include <omp.h>

int main(void)
{
    int x = 10;

    #pragma omp parallel shared(x)
    {
        if(omp_get_thread_num() == 2){
            x = 12;
        }
        printf("Thread %d: x = %d\n",
               omp_get_thread_num(), x);
    }

    return 0;
}
