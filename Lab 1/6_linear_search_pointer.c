#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n, key, found = 0;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Invalid size.\n");
        return 1;
    }

    int *arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter %d integers:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", (arr + i));   /* equivalent to &arr[i] */
    }

    printf("Enter key element to search: ");
    scanf("%d", &key);

    printf("Positions where %d was found: ", key);
    for (int i = 0; i < n; i++) {
        if (*(arr + i) == key) {   /* pointer arithmetic instead of arr[i] */
            printf("%d ", i);      /* 0-based index */
            found = 1;
        }
    }

    if (found)
        printf("\nElement %d found in the array.\n", key);
    else
        printf("\nElement %d not found in the array.\n", key);

    free(arr);
    return 0;
}