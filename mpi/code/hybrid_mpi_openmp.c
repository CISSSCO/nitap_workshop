#include <stdio.h>
#include <mpi.h>
#include <omp.h>

#define N 1000000

int main(int argc, char *argv[])
{
    int rank, size;
    int provided;

    long long local_sum = 0;
    long long global_sum = 0;

    MPI_Init_thread(
        &argc,
        &argv,
        MPI_THREAD_FUNNELED,
        &provided
    );

    if (provided < MPI_THREAD_FUNNELED)
    {
        fprintf(stderr, "Required MPI thread support unavailable.\n");
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (N % size != 0)
    {
        if (rank == 0)
            printf("N must be divisible by the number of MPI processes.\n");

        MPI_Finalize();
        return 0;
    }

    long long elements_per_process = N / size;

    long long start = rank * elements_per_process + 1;
    long long end = start + elements_per_process - 1;

    /*
       Each MPI process performs its own OpenMP computation.
       Only the main thread will make MPI calls.
    */

    #pragma omp parallel for reduction(+:local_sum)
    for (long long i = start; i <= end; i++)
    {
        local_sum += i;
    }

    printf("Rank %d local sum = %lld\n", rank, local_sum);

    /*
       Combine the local sums from all MPI processes.
    */

    MPI_Reduce(
        &local_sum,
        &global_sum,
        1,
        MPI_LONG_LONG,
        MPI_SUM,
        0,
        MPI_COMM_WORLD
    );

    if (rank == 0)
    {
        printf("\nTotal sum = %lld\n", global_sum);
    }

    MPI_Finalize();

    return 0;
}
