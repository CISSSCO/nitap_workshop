#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int send_value, recv_value;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size != 2)
    {
        if (rank == 0)
            printf("Run this program with exactly 2 processes.\n");

        MPI_Finalize();
        return 0;
    }

    send_value = rank + 100;

    int partner = 1 - rank;

    MPI_Sendrecv(
        &send_value, 1, MPI_INT, partner, 0,
        &recv_value, 1, MPI_INT, partner, 0,
        MPI_COMM_WORLD, MPI_STATUS_IGNORE
    );

    printf("Rank %d sent %d and received %d\n",
           rank, send_value, recv_value);

    MPI_Finalize();

    return 0;
}
