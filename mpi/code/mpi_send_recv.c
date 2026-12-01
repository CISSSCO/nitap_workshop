#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, number;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0)
    {
        number = 100;

        MPI_Send(&number, 1, MPI_INT, 1, 0,
                 MPI_COMM_WORLD);

        printf("Rank 0 sent: %d\n", number);
    }
    else if (rank == 1)
    {
        MPI_Recv(&number, 1, MPI_INT, 0, 0,
                 MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        printf("Rank 1 received: %d\n", number);
    }

    MPI_Finalize();

    return 0;
}
