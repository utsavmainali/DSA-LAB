#include <stdio.h>

#define MAX_SIZE 100

void insertElement(int arr[], int *n, int element, int position) {
    if (*n >= MAX_SIZE) {
        printf("Cannot insert: array is full.\n");
        return;
    }
    if (position < 0 || position > *n) {
        printf("Invalid position for insertion.\n");
        return;
    }


    for (int i = *n; i > position; i--) {
        arr[i] = arr[i - 1];
    }

    arr[position] = element;
    (*n)++;
}


void deleteElement(int arr[], int *n, int position) {
    if (position < 0 || position >= *n) {
        printf("Invalid position for deletion.\n");
        return;
    }

    for (int i = position; i < *n - 1; i++) {
        arr[i] = arr[i + 1];
    }

    (*n)--;
}

void printArray(int arr[], int n) {
    printf("Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(void) {
    int arr[MAX_SIZE];
    int n;

    printf("Enter number of elements (n < 100): ");
    scanf("%d", &n);

    if (n < 0 || n >= MAX_SIZE) {
        printf("Invalid size.\n");
        return 1;
    }

    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("\nOriginal ");
    printArray(arr, n);

 
    int element, position;
    printf("\nEnter element to insert: ");
    scanf("%d", &element);
    printf("Enter position to insert at (0-based): ");
    scanf("%d", &position);

    insertElement(arr, &n, element, position);
    printf("After insertion -> ");
    printArray(arr, n);

 
    printf("\nEnter position to delete from (0-based): ");
    scanf("%d", &position);

    deleteElement(arr, &n, position);
    printf("After deletion -> ");
    printArray(arr, n);

    return 0;
}