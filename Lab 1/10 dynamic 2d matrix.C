/*
 * Q10: Dynamic 2D Matrix using Array of Pointers
 * -------------------------------------------------
 * Creates a 2D matrix (rows and columns from user input) using
 * dynamic memory allocation. Allocates an array of pointers
 * (int **matrix), then allocates memory for each row separately.
 * Takes input, prints the matrix, and carefully frees all allocated
 * memory (each row first, then the main pointer).
 */

#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int rows, cols;

    printf("Enter number of rows: ");
    scanf("%d", &rows);
    printf("Enter number of columns: ");
    scanf("%d", &cols);

    if (rows <= 0 || cols <= 0) {
        printf("Invalid dimensions.\n");
        return 1;
    }

    /* Step 1: Allocate an array of 'rows' int pointers */
    int **matrix = (int **)malloc(rows * sizeof(int *));
    if (matrix == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    /* Step 2: Allocate memory for each row */
    for (int i = 0; i < rows; i++) {
        matrix[i] = (int *)malloc(cols * sizeof(int));
        if (matrix[i] == NULL) {
            printf("Memory allocation failed for row %d.\n", i);
            /* free previously allocated rows before exiting */
            for (int k = 0; k < i; k++) {
                free(matrix[k]);
            }
            free(matrix);
            return 1;
        }
    }

    /* Step 3: Take input for the matrix */
    printf("Enter %d x %d matrix elements:\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }

    /* Step 4: Print the matrix */
    printf("\nMatrix:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d ", matrix[i][j]);
        }
        printf("\n");
    }

    /* Step 5: Free memory - each row first, then the main pointer */
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
    matrix = NULL;

    printf("\nAll allocated memory has been freed successfully.\n");
    return 0;
}