#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank;
    int data[5] = {10, 20, 30, 40, 50};
    int received[5];

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0)
    {
        MPI_Send(data, 5, MPI_INT, 1, 0,
                 MPI_COMM_WORLD);

        printf("Rank 0 sent the array.\n");
    }
    else if (rank == 1)
    {
        MPI_Recv(received, 5, MPI_INT, 0, 0,
                 MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        printf("Rank 1 received: ");

        for (int i = 0; i < 5; i++)
            printf("%d ", received[i]);

        printf("\n");
    }

    MPI_Finalize();

    return 0;
}
