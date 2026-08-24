

#include <stdio.h>
#include <stdlib.h>

#define INITIAL_SIZE 5
#define NEW_SIZE 10

int main(void) {
    
    int *arr = (int *)malloc(INITIAL_SIZE * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    
    printf("Enter %d integers:\n", INITIAL_SIZE);
    for (int i = 0; i < INITIAL_SIZE; i++) {
        scanf("%d", &arr[i]);
    }

    
    int *temp = (int *)realloc(arr, NEW_SIZE * sizeof(int));
    if (temp == NULL) {
        printf("Memory reallocation failed.\n");
        free(arr);
        return 1;
    }
    arr = temp;

    
    printf("Enter %d more integers:\n", NEW_SIZE - INITIAL_SIZE);
    for (int i = INITIAL_SIZE; i < NEW_SIZE; i++) {
        scanf("%d", &arr[i]);
    }

    
    printf("\nComplete array (%d elements):\n", NEW_SIZE);
    for (int i = 0; i < NEW_SIZE; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    free(arr);
    arr = NULL;

    return 0;
}