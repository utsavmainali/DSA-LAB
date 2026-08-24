/*
 * Q8: Matrix Addition and Transpose (3x3)
 * -----------------------------------------
 * Takes two 3x3 matrices as input, computes their addition and
 * transpose, and displays the results.
 *
 * Challenge: Uses a single pointer (int *ptr) to traverse the 2D
 * array in a nested loop, proving that 2D arrays are stored in
 * contiguous row-major order in memory.
 */

#include <stdio.h>

#define ROWS 3
#define COLS 3

void inputMatrix(int mat[ROWS][COLS], const char *name) {
    printf("Enter elements of matrix %s (%dx%d):\n", name, ROWS, COLS);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            scanf("%d", &mat[i][j]);
        }
    }
}

void printMatrix(int mat[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%4d ", mat[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int a[ROWS][COLS], int b[ROWS][COLS], int result[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

/* Transpose only makes structural sense for a square matrix here
 * since ROWS == COLS; result[j][i] = original[i][j] */
void transposeMatrix(int mat[ROWS][COLS], int result[COLS][ROWS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            result[j][i] = mat[i][j];
        }
    }
}

/* Traverses a 2D array using a single pointer and pointer arithmetic,
 * proving 2D arrays are stored contiguously in row-major order. */
void traverseWithPointer(int mat[ROWS][COLS]) {
    int *ptr = &mat[0][0];   /* points to the very first element */

    printf("Traversing via single pointer (row-major order):\n");
    for (int i = 0; i < ROWS * COLS; i++) {
        printf("%4d ", *(ptr + i));
        if ((i + 1) % COLS == 0)
            printf("\n");
    }
}

int main(void) {
    int a[ROWS][COLS], b[ROWS][COLS];
    int sum[ROWS][COLS];
    int transposeA[COLS][ROWS];

    inputMatrix(a, "A");
    inputMatrix(b, "B");

    printf("\nMatrix A:\n");
    printMatrix(a);
    printf("\nMatrix B:\n");
    printMatrix(b);

    addMatrices(a, b, sum);
    printf("\nSum of A and B:\n");
    printMatrix(sum);

    transposeMatrix(a, transposeA);
    printf("\nTranspose of A:\n");
    printMatrix(transposeA);

    printf("\n--- Challenge: Row-Major Order Proof ---\n");
    traverseWithPointer(a);

    return 0;
}