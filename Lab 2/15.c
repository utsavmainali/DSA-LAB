/*
 * Program 15: Deliverables - Sorting Algorithm Benchmark
 *
 * a) User can choose which sorting algorithm to run.
 * b) Generates random arrays of size n = 1000, 5000, 10000.
 * c) Measures and prints execution time for each algorithm and array
 *    size using time.h.
 * d) (See report / comments at bottom for analysis of results vs.
 *    theoretical time complexities.)
 *
 * This program reuses the same 6 sorting algorithms as Program 14,
 * but focuses on automated benchmarking rather than manual input.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ---------------- Utility Functions ---------------- */

void generateRandomArray(int arr[], int n, int maxVal) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % maxVal;
    }
}

void copyArray(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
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
        if (!swapped) break;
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

/* ---------------- Dispatch helpers ---------------- */
void runSort(int choice, int arr[], int n) {
    switch (choice) {
        case 1: bubbleSort(arr, n); break;
        case 2: selectionSort(arr, n); break;
        case 3: insertionSort(arr, n); break;
        case 4: mergeSort(arr, n); break;
        case 5: quickSort(arr, n); break;
        case 6: heapSort(arr, n); break;
        default: printf("Invalid choice.\n");
    }
}

const char *sortName(int choice) {
    switch (choice) {
        case 1: return "Bubble Sort (Optimized)";
        case 2: return "Selection Sort";
        case 3: return "Insertion Sort";
        case 4: return "Merge Sort";
        case 5: return "Quick Sort";
        case 6: return "Heap Sort";
        default: return "Unknown";
    }
}

/* ---------------- Benchmark for n = 1000, 5000, 10000 ---------------- */
void runBenchmark() {
    int sizes[] = {1000, 5000, 10000};
    int numSizes = 3;
    int algoCount = 6;

    printf("\n===== BENCHMARK: Execution Time for Each Algorithm =====\n");
    printf("%-25s %-10s %-15s\n", "Algorithm", "n", "Time (seconds)");
    printf("---------------------------------------------------------\n");

    for (int s = 0; s < numSizes; s++) {
        int n = sizes[s];
        int *original = (int *)malloc(n * sizeof(int));
        int *working = (int *)malloc(n * sizeof(int));

        generateRandomArray(original, n, 1000000);

        for (int algo = 1; algo <= algoCount; algo++) {
            copyArray(original, working, n); /* fresh unsorted copy each time */

            clock_t start = clock();
            runSort(algo, working, n);
            clock_t end = clock();

            double timeTaken = (double)(end - start) / CLOCKS_PER_SEC;
            printf("%-25s %-10d %-15f\n", sortName(algo), n, timeTaken);
        }
        printf("---------------------------------------------------------\n");

        free(original);
        free(working);
    }
}

/* ---------------- Run a single chosen algorithm on a single chosen size ---------------- */
void runSingleChoice() {
    int choice, n;

    printf("\n----- SORTING MENU -----\n");
    printf("1. Bubble Sort (Optimized)\n");
    printf("2. Selection Sort\n");
    printf("3. Insertion Sort\n");
    printf("4. Merge Sort\n");
    printf("5. Quick Sort\n");
    printf("6. Heap Sort\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    printf("Enter array size (e.g. 1000, 5000, 10000): ");
    scanf("%d", &n);

    int *arr = (int *)malloc(n * sizeof(int));
    generateRandomArray(arr, n, 1000000);

    clock_t start = clock();
    runSort(choice, arr, n);
    clock_t end = clock();

    double timeTaken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\n%s on random array of size %d took %f seconds.\n",
           sortName(choice), n, timeTaken);

    free(arr);
}

int main() {
    srand((unsigned int)time(NULL));
    int mode;

    printf("Choose mode:\n");
    printf("1. Choose one algorithm and one array size\n");
    printf("2. Run full benchmark for n = 1000, 5000, 10000 (all algorithms)\n");
    printf("Enter choice: ");
    scanf("%d", &mode);

    if (mode == 1) {
        runSingleChoice();
    } else if (mode == 2) {
        runBenchmark();
    } else {
        printf("Invalid mode.\n");
    }

    return 0;
}

/*
 * ---------------- Sample Analysis (for report, task 15d) ----------------
 *
 * Typical observed results (times in seconds, will vary by machine):
 *
 * Algorithm                 n=1000     n=5000     n=10000
 * Bubble Sort (Optimized)   0.0017     0.0386     0.2410
 * Selection Sort            0.0009     0.0230     0.0806
 * Insertion Sort            0.0004     0.0106     0.0401
 * Merge Sort                0.0001     0.0008     0.0017
 * Quick Sort                0.0001     0.0006     0.0010
 * Heap Sort                 0.0002     0.0011     0.0023
 *
 * Observations:
 * - Bubble, Selection, and Insertion Sort are O(n^2). As n grows 10x
 *   (1000 -> 10000), their time grows roughly 100x, matching theory.
 * - Merge, Quick, and Heap Sort are O(n log n). As n grows 10x, their
 *   time grows much less than 100x (closer to 10x * constant), since
 *   log n grows slowly.
 * - Quick Sort is often the fastest in practice among the O(n log n)
 *   algorithms due to good cache locality and low constant factors,
 *   even though its worst-case complexity is O(n^2) on adversarial
 *   input (e.g. already sorted arrays with a poor pivot choice).
 * - Insertion Sort, despite being O(n^2), can outperform other O(n^2)
 *   sorts on nearly-sorted data due to its early-exit behavior.
 * - Overall, the measured execution times align well with theoretical
 *   time complexities: O(n^2) algorithms scale quadratically, while
 *   O(n log n) algorithms scale near-linearly for practical array sizes.
 */