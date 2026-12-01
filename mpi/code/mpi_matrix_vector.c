#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 100

int main(int argc, char *argv[])
{
    int rank, size;

    int A[N][N];
    int B[N];
    int C[N];

    int rows_per_process;
    int *local_A;
    int *local_C;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (N % size != 0)
    {
        if (rank == 0)
            printf("N must be divisible by process count.\n");

        MPI_Finalize();
        return 0;
    }

    rows_per_process = N / size;

    local_A = malloc(rows_per_process * N * sizeof(int));
    local_C = malloc(rows_per_process * sizeof(int));

    if (local_A == NULL || local_C == NULL)
        MPI_Abort(MPI_COMM_WORLD, 1);

    if (rank == 0)
    {
        int value = 1;

        for (int i = 0; i < N; i++)
        {
            B[i] = i + 1;

            for (int j = 0; j < N; j++)
                A[i][j] = value++;
        }

        printf("Matrix A:\n");

        for (int i = 0; i < N; i++)
        {
            for (int j = 0; j < N; j++)
                printf("%d ", A[i][j]);

            printf("\n");
        }
    }

    /* Distribute matrix rows */
    MPI_Scatter(
        A,
        rows_per_process * N,
        MPI_INT,
        local_A,
        rows_per_process * N,
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    /* Distribute vector to all processes */
    MPI_Bcast(
        B,
        N,
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    /* Local matrix-vector multiplication */
    for (int i = 0; i < rows_per_process; i++)
    {
        local_C[i] = 0;

        for (int j = 0; j < N; j++)
            local_C[i] += local_A[i * N + j] * B[j];
    }

    /* Collect partial results */
    MPI_Gather(
        local_C,
        rows_per_process,
        MPI_INT,
        C,
        rows_per_process,
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    if (rank == 0)
    {
        printf("\nResult vector:\n");

        for (int i = 0; i < N; i++)
            printf("%d ", C[i]);

        printf("\n");
    }

    free(local_A);
    free(local_C);

    MPI_Finalize();

    return 0;
}
