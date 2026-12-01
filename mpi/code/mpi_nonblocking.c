#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int send_value, recv_value;

    MPI_Request request;
    MPI_Status status;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size != 2)
    {
        if (rank == 0)
            printf("Run with exactly 2 processes.\n");

        MPI_Finalize();
        return 0;
    }

    if (rank == 0)
    {
        send_value = 500;

        MPI_Isend(&send_value, 1, MPI_INT, 1, 0,
                  MPI_COMM_WORLD, &request);

        printf("Rank 0 can perform other work here.\n");

        MPI_Wait(&request, &status);
    }
    else if (rank == 1)
    {
        MPI_Irecv(&recv_value, 1, MPI_INT, 0, 0,
                  MPI_COMM_WORLD, &request);

        printf("Rank 1 can perform other work here.\n");

        MPI_Wait(&request, &status);

        printf("Rank 1 received: %d\n", recv_value);
    }

    MPI_Finalize();

    return 0;
}
