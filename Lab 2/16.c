/*
 * Program 16: Searching Algorithms - Linear vs Binary Search
 *
 * a) Linear Search on an unsorted array
 * b) Binary Search on a sorted array
 * c-f) Create sorted array, search for elements at beginning, middle,
 *      and end using both methods, and report time taken for each.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
/* ---------------- Linear Search ---------------- */
/* Works on any array (sorted or unsorted). Returns index or -1. */
int linearSearch(int arr[], int n, int key) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}
/* ---------------- Binary Search ---------------- */
/* Requires a SORTED array. Returns index or -1. (Iterative version) */
int binarySearch(int arr[], int n, int key) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == key) {
            return mid;
        } else if (arr[mid] < key) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}
/* ---------------- Utility ---------------- */
void generateSortedArray(int arr[], int n) {
    /* Simple sorted array: 0, 2, 4, 6, ... (guarantees uniqueness & order) */
    for (int i = 0; i < n; i++) {
        arr[i] = i * 2;
    }
}
void timeSearch(const char *label, int arr[], int n, int key,
                 int (*searchFunc)(int[], int, int)) {
    clock_t start = clock();
    int index = searchFunc(arr, n, key);
    clock_t end = clock();
    double timeTaken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("%-30s key=%-10d found_at_index=%-10d time=%.9f seconds\n",
           label, key, index, timeTaken);
}
int main() {
    int n;
    printf("Enter size of sorted array to generate: ");
    scanf("%d", &n);
    if (n <= 0) {
        printf("Invalid size.\n");
        return 1;
    }
    int *arr = (int *)malloc(n * sizeof(int));
    generateSortedArray(arr, n);
    /* Elements at beginning, middle, and end */
    int beginKey = arr[0];
    int middleKey = arr[n / 2];
    int endKey = arr[n - 1];
    printf("\nArray size: %d\n", n);
    printf("Beginning element: %d | Middle element: %d | End element: %d\n\n",
           beginKey, middleKey, endKey);
    printf("===== LINEAR SEARCH =====\n");
    timeSearch("Linear Search (beginning)", arr, n, beginKey, linearSearch);
    timeSearch("Linear Search (middle)", arr, n, middleKey, linearSearch);
    timeSearch("Linear Search (end)", arr, n, endKey, linearSearch);
    printf("\n===== BINARY SEARCH =====\n");
    timeSearch("Binary Search (beginning)", arr, n, beginKey, binarySearch);
    timeSearch("Binary Search (middle)", arr, n, middleKey, binarySearch);
    timeSearch("Binary Search (end)", arr, n, endKey, binarySearch);
    printf("\n===== NOT FOUND CASE =====\n");
    int missingKey = -1; /* guaranteed not in array since arr contains only non-negative evens */
    timeSearch("Linear Search (not found)", arr, n, missingKey, linearSearch);
    timeSearch("Binary Search (not found)", arr, n, missingKey, binarySearch);
    printf("\nNote: For small n, timings may show 0.000000000 seconds because\n");
    printf("the operation completes faster than clock() resolution can measure.\n");
    printf("Run with larger n (e.g. 1,000,000+) to see clearer differences,\n");
    printf("or search many times in a loop and average the results.\n");
    free(arr);
    return 0;
}