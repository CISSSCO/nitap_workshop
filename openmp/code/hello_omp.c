#include <stdio.h>
#include <omp.h>

int main()
{
    #pragma omp parallel
    {
        printf("Hello from OpenMP!\n");
    }

    return 0;
}
