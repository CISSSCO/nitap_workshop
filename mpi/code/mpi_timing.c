#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;

    double start, end;
    double local_time, max_time;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    MPI_Barrier(MPI_COMM_WORLD);

    start = MPI_Wtime();

    long long sum = 0;

    for (long long i = 0; i < 100000000; i++)
        sum += i;

    end = MPI_Wtime();

    local_time = end - start;

    MPI_Reduce(
        &local_time,
        &max_time,
        1,
        MPI_DOUBLE,
        MPI_MAX,
        0,
        MPI_COMM_WORLD
    );

    if (rank == 0)
    {
        printf("Processes: %d\n", size);
        printf("Maximum process execution time: %f seconds\n",
               max_time);
    }

    MPI_Finalize();

    return 0;
}
