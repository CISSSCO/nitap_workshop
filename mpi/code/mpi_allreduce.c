#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank;
    int local_value;
    int global_sum;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    local_value = (rank + 1) * 10;

    MPI_Allreduce(
        &local_value,
        &global_sum,
        1,
        MPI_INT,
        MPI_SUM,
        MPI_COMM_WORLD
    );

    printf("Rank %d: local = %d, global sum = %d\n",
           rank, local_value, global_sum);

    MPI_Finalize();

    return 0;
}
