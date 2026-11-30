#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define ROWS 16384
#define COLS 16384

int main(void) {
    printf("Allocating matrix %d x %d (%.2f MB)...\n", 
           ROWS, COLS, (double)ROWS * COLS * sizeof(double) / (1024 * 1024));

    double *A = (double *)malloc(ROWS * COLS * sizeof(double));
    double *x = (double *)malloc(COLS * sizeof(double));
    double *y = (double *)malloc(ROWS * sizeof(double));

    if (!A || !x || !y) {
        fprintf(stderr, "Out of memory!\n");
        return 1;
    }

    #pragma omp parallel for default(none) shared(A, x, y)
    for (int i = 0; i < COLS; i++) x[i] = 1.0;

    #pragma omp parallel for collapse(2) default(none) shared(A)
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            A[i * COLS + j] = 1.0;
        }
    }

    // Benchmark Parallel Matrix-Vector Multiply
    double t0 = omp_get_wtime();
    #pragma omp parallel for default(none) shared(A, x, y) schedule(static)
    for (int i = 0; i < ROWS; i++) {
        double dot = 0.0;
        for (int j = 0; j < COLS; j++) {
            dot += A[i * COLS + j] * x[j];
        }
        y[i] = dot;
    }
    double t1 = omp_get_wtime();

    printf("Matrix-Vector multiply completed in %.4f seconds.\n", t1 - t0);
    printf("Verification y[0] = %.1f (Expected: %.1f)\n", y[0], (double)COLS);

    free(A); free(x); free(y);
    return 0;
}
