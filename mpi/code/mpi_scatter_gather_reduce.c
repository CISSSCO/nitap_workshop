#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define ELEMENTS_PER_PROCESS 100

int main(int argc, char *argv[])
{
    int rank, size;

    int *data = NULL;
    int local_data[ELEMENTS_PER_PROCESS];

    int local_sum = 0;
    int global_sum = 0;

    int *gathered_sums = NULL;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int total_elements = size * ELEMENTS_PER_PROCESS;

    if (rank == 0)
    {
        data = malloc(total_elements * sizeof(int));
        gathered_sums = malloc(size * sizeof(int));

        if (data == NULL || gathered_sums == NULL)
        {
            fprintf(stderr, "Memory allocation failed\n");
            MPI_Abort(MPI_COMM_WORLD, 1);
        }

        for (int i = 0; i < total_elements; i++)
            data[i] = i + 1;

        printf("Original array: ");

        for (int i = 0; i < total_elements; i++)
            printf("%d ", data[i]);

        printf("\n\n");
    }

    /* Step 1: Distribute data */
    MPI_Scatter(
        data,
        ELEMENTS_PER_PROCESS,
        MPI_INT,
        local_data,
        ELEMENTS_PER_PROCESS,
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    /* Step 2: Local computation */
    for (int i = 0; i < ELEMENTS_PER_PROCESS; i++)
        local_sum += local_data[i];

    printf("Rank %d local sum = %d\n", rank, local_sum);

    /* Step 3: Collect local sums */
    MPI_Gather(
        &local_sum,
        1,
        MPI_INT,
        gathered_sums,
        1,
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    /* Step 4: Calculate global sum */
    MPI_Reduce(
        &local_sum,
        &global_sum,
        1,
        MPI_INT,
        MPI_SUM,
        0,
        MPI_COMM_WORLD
    );

    if (rank == 0)
    {
        printf("\nLocal sums collected using MPI_Gather:\n");

        for (int i = 0; i < size; i++)
            printf("Rank %d sum = %d\n", i, gathered_sums[i]);

        printf("\nGlobal sum using MPI_Reduce = %d\n",
               global_sum);

        free(data);
        free(gathered_sums);
    }

    MPI_Finalize();

    return 0;
}
