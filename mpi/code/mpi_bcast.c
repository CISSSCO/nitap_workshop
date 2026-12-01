#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, number;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0)
    {
        number = 500;
        printf("Rank 0 is broadcasting %d\n", number);
    }

    MPI_Bcast(&number, 1, MPI_INT, 0, MPI_COMM_WORLD);

    printf("Rank %d received number = %d\n", rank, number);

    MPI_Finalize();

    return 0;
}
