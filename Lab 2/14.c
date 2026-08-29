/*
 * Program 14: Implementation of Sorting Algorithms
 *
 * a) Single program implementing:
 * b) Bubble Sort (Optimized)
 * c) Selection Sort
 * d) Insertion Sort
 * e) Merge Sort
 * f) Quick Sort
 * g) Heap Sort
 *
 * User can choose which sorting algorithm to run on their own array.
 */
#include <stdio.h>
#include <stdlib.h>
/* ---------------- Utility Functions ---------------- */
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
/* ---------------- Bubble Sort (Optimized) ---------------- */
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                swapped = 1;
            }
        }
        if (!swapped) break; /* array already sorted, stop early */
    }
}
/* ---------------- Selection Sort ---------------- */
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) swap(&arr[minIdx], &arr[i]);
    }
}
/* ---------------- Insertion Sort ---------------- */
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}
/* ---------------- Merge Sort ---------------- */
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    free(L);
    free(R);
}
void mergeSortHelper(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortHelper(arr, left, mid);
        mergeSortHelper(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}
void mergeSort(int arr[], int n) {
    mergeSortHelper(arr, 0, n - 1);
}
/* ---------------- Quick Sort ---------------- */
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}
void quickSortHelper(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortHelper(arr, low, pi - 1);
        quickSortHelper(arr, pi + 1, high);
    }
}
void quickSort(int arr[], int n) {
    quickSortHelper(arr, 0, n - 1);
}
/* ---------------- Heap Sort ---------------- */
void heapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;
    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest);
    }
}
void heapSort(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }
    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0);
    }
}
/* ---------------- Menu-driven main ---------------- */
int main() {
    int n, choice;
    printf("Enter size of array: ");
    scanf("%d", &n);
    int *arr = (int *)malloc(n * sizeof(int));
    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    do {
        printf("\n----- SORTING MENU -----\n");
        printf("1. Bubble Sort (Optimized)\n");
        printf("2. Selection Sort\n");
        printf("3. Insertion Sort\n");
        printf("4. Merge Sort\n");
        printf("5. Quick Sort\n");
        printf("6. Heap Sort\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                bubbleSort(arr, n);
                printf("Sorted array (Bubble Sort): ");
                printArray(arr, n);
                break;
            case 2:
                selectionSort(arr, n);
                printf("Sorted array (Selection Sort): ");
                printArray(arr, n);
                break;
            case 3:
                insertionSort(arr, n);
                printf("Sorted array (Insertion Sort): ");
                printArray(arr, n);
                break;
            case 4:
                mergeSort(arr, n);
                printf("Sorted array (Merge Sort): ");
                printArray(arr, n);
                break;
            case 5:
                quickSort(arr, n);
                printf("Sorted array (Quick Sort): ");
                printArray(arr, n);
                break;
            case 6:
                heapSort(arr, n);
                printf("Sorted array (Heap Sort): ");
                printArray(arr, n);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);
    free(arr);
    return 0;
}