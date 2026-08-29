#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 1000
void traverse(int arr[], int n) {
    if (n == 0) {
        printf("Array is empty.\n");
        return;
    }
    printf("Array elements: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}
int insertElement(int arr[], int n, int pos, int value, int capacity) {
    if (n >= capacity) {
        printf("Cannot insert: array is full.\n");
        return n;
    }
    if (pos < 0 || pos > n) {
        printf("Invalid position for insertion.\n");
        return n;
    }
    for (int i = n; i > pos; i--) {
        arr[i] = arr[i - 1];
    }
    arr[pos] = value;
    return n + 1;
}
int deleteElement(int arr[], int n, int pos) {
    if (pos < 0 || pos >= n) {
        printf("Invalid position for deletion.\n");
        return n;
    }
    for (int i = pos; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    return n - 1;
}
int linearSearch(int arr[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}
int secondLargest(int arr[], int n) {
    if (n < 2) {
        printf("Array must have at least 2 elements.\n");
        return -1; 
    }
    int first = -1, second = -1;
    int firstSet = 0, secondSet = 0;
    for (int i = 0; i < n; i++) {
        if (!firstSet || arr[i] > first) {
            second = first;
            secondSet = firstSet;
            first = arr[i];
            firstSet = 1;
        } else if (arr[i] != first && (!secondSet || arr[i] > second)) {
            second = arr[i];
            secondSet = 1;
        }
    }
    if (!secondSet) {
        printf("No distinct second largest element exists.\n");
        return -1;
    }
    return second;
}
int main() {
    int arr[MAX_SIZE];
    int n, choice, value, pos, result;
    printf("Enter size of array (n): ");
    scanf("%d", &n);
    if (n < 0 || n > MAX_SIZE) {
        printf("Invalid size.\n");
        return 1;
    }
    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    do {
        printf("\n----- MENU -----\n");
        printf("1. Traverse and display array\n");
        printf("2. Insert element at a position\n");
        printf("3. Delete element from a position\n");
        printf("4. Linear Search for an element\n");
        printf("5. Find second largest element\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                traverse(arr, n);
                break;
            case 2:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                printf("Enter position (0 to %d): ", n);
                scanf("%d", &pos);
                n = insertElement(arr, n, pos, value, MAX_SIZE);
                traverse(arr, n);
                break;
            case 3:
                printf("Enter position to delete (0 to %d): ", n - 1);
                scanf("%d", &pos);
                n = deleteElement(arr, n, pos);
                traverse(arr, n);
                break;
            case 4:
                printf("Enter value to search: ");
                scanf("%d", &value);
                result = linearSearch(arr, n, value);
                if (result != -1)
                    printf("Element %d found at index %d.\n", value, result);
                else
                    printf("Element %d not found.\n", value);
                break;
            case 5:
                result = secondLargest(arr, n);
                if (result != -1 || n >= 2)
                    printf("Second largest element: %d\n", result);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);
    return 0;
}