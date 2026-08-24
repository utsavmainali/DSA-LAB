/*
 * Q11: Dynamic Array Resizing using realloc()
 * -----------------------------------------------
 * Dynamically allocates an array of 5 integers, populates them,
 * then uses realloc() to grow the array to 10 integers, adds 5
 * more integers into the newly allocated space, and prints the
 * complete array.
 */

#include <stdio.h>
#include <stdlib.h>

#define INITIAL_SIZE 5
#define NEW_SIZE 10

int main(void) {
    /* Step 1: Allocate memory for 5 integers */
    int *arr = (int *)malloc(INITIAL_SIZE * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    /* Step 2: Populate the first 5 integers */
    printf("Enter %d integers:\n", INITIAL_SIZE);
    for (int i = 0; i < INITIAL_SIZE; i++) {
        scanf("%d", &arr[i]);
    }

    /* Step 3: Use realloc() to increase the size to 10 integers */
    int *temp = (int *)realloc(arr, NEW_SIZE * sizeof(int));
    if (temp == NULL) {
        printf("Memory reallocation failed.\n");
        free(arr);
        return 1;
    }
    arr = temp;

    /* Step 4: Add 5 more integers into the newly allocated space */
    printf("Enter %d more integers:\n", NEW_SIZE - INITIAL_SIZE);
    for (int i = INITIAL_SIZE; i < NEW_SIZE; i++) {
        scanf("%d", &arr[i]);
    }

    /* Step 5: Print the complete array */
    printf("\nComplete array (%d elements):\n", NEW_SIZE);
    for (int i = 0; i < NEW_SIZE; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    free(arr);
    arr = NULL;

    return 0;
}