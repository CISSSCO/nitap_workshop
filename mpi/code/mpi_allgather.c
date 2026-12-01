#include <stdio.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int local_value;
    int *all_values;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    local_value = rank * 10;

    all_values = malloc(size * sizeof(int));

    MPI_Allgather(
        &local_value, 1, MPI_INT,
        all_values, 1, MPI_INT,
        MPI_COMM_WORLD
    );

    printf("Rank %d received: ", rank);

    for (int i = 0; i < size; i++)
        printf("%d ", all_values[i]);

    printf("\n");

    free(all_values);

    MPI_Finalize();

    return 0;
}
