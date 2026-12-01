#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int color;

    MPI_Comm new_comm;
    int new_rank, new_size;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    color = rank % 2;

    MPI_Comm_split(
        MPI_COMM_WORLD,
        color,
        rank,
        &new_comm
    );

    MPI_Comm_rank(new_comm, &new_rank);
    MPI_Comm_size(new_comm, &new_size);

    printf("World rank %d belongs to group %d, "
           "new rank %d, group size %d\n",
           rank, color, new_rank, new_size);

    MPI_Comm_free(&new_comm);

    MPI_Finalize();

    return 0;
}
