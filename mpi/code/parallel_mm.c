#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 2000

int main(int argc, char *argv[])
{
    int rank, size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Calculate rows assigned to each process
    int *sendcounts = malloc(size * sizeof(int));
    int *displs = malloc(size * sizeof(int));

    int *recvcounts = malloc(size * sizeof(int));
    int *rdispls = malloc(size * sizeof(int));

    int base = N / size;
    int remainder = N % size;

    int offset = 0;

    for (int p = 0; p < size; p++) {
        int rows = base + (p < remainder ? 1 : 0);

        sendcounts[p] = rows * N;
        displs[p] = offset * N;

        recvcounts[p] = rows * N;
        rdispls[p] = offset * N;

        offset += rows;
    }

    int local_rows = base + (rank < remainder ? 1 : 0);

    // Allocate local matrices
    double *local_A = malloc(local_rows * N * sizeof(double));
    double *B = malloc(N * N * sizeof(double));
    double *local_C = calloc(local_rows * N, sizeof(double));

    double *A = NULL;
    double *C = NULL;

    if (rank == 0) {
        A = malloc(N * N * sizeof(double));
        C = malloc(N * N * sizeof(double));

        // Initialize matrices
        for (int i = 0; i < N * N; i++) {
            A[i] = 1.0;
            B[i] = 2.0;
        }
    }

    // Distribute matrix A among processes
    MPI_Scatterv(
        A, sendcounts, displs, MPI_DOUBLE,
        local_A, local_rows * N, MPI_DOUBLE,
        0, MPI_COMM_WORLD
    );

    // Broadcast complete matrix B to all processes
    MPI_Bcast(
        B, N * N, MPI_DOUBLE,
        0, MPI_COMM_WORLD
    );

    MPI_Barrier(MPI_COMM_WORLD);
    double start = MPI_Wtime();

    // Local matrix multiplication
    for (int i = 0; i < local_rows; i++) {
        for (int k = 0; k < N; k++) {
            double temp = local_A[i * N + k];

            for (int j = 0; j < N; j++) {
                local_C[i * N + j] +=
                    temp * B[k * N + j];
            }
        }
    }

    // Gather result from all processes
    MPI_Gatherv(
        local_C, local_rows * N, MPI_DOUBLE,
        C, recvcounts, rdispls, MPI_DOUBLE,
        0, MPI_COMM_WORLD
    );

    double local_time = MPI_Wtime() - start;
    double max_time;

    // Find maximum execution time across processes
    MPI_Reduce(
        &local_time, &max_time, 1, MPI_DOUBLE,
        MPI_MAX, 0, MPI_COMM_WORLD
    );

    if (rank == 0) {
        printf("\nMPI Matrix Multiplication\n");
        printf("Matrix Size: %d x %d\n", N, N);
        printf("Number of Processes: %d\n", size);
        printf("Execution Time: %.4f seconds\n", max_time);
        printf("C[0][0] = %.2f\n", C[0]);
    }

    free(local_A);
    free(B);
    free(local_C);
    free(sendcounts);
    free(displs);
    free(recvcounts);
    free(rdispls);

    if (rank == 0) {
        free(A);
        free(C);
    }

    MPI_Finalize();

    return 0;
}
