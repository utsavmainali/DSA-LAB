
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;

    printf("Enter the size of the array: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid size.\n");
        return 1;
    }

    /* Dynamically allocate memory for n integers */
    int *arr = (int *)malloc(n * sizeof(int));

    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    /* Fill the array with squares of indices */
    for (int i = 0; i < n; i++) {
        arr[i] = i * i;
    }

    
    printf("Array contents (index^2):\n");
    for (int i = 0; i < n; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    
    free(arr);
    arr = NULL;   
    
    printf("\nMemory freed successfully.\n");
    return 0;
}