// Name: Muhammad Hissan Saqib
// CMS: 543530
// Section: BSCS-15-D

#include <iostream>
#include <utility>

// Restores max-heap property downward for active size n
void maxHeapify(int arr[], int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }
    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }

    if (largest != i) {
        std::swap(arr[i], arr[largest]);
        maxHeapify(arr, n, largest);
    }
}

// Builds max-heap from arbitrary array
void buildMaxHeap(int arr[], int n) {
    for (int i = (n / 2) - 1; i >= 0; --i) {
        maxHeapify(arr, n, i);
    }
}

// Helper to print array marking boundary between active heap and sorted suffix
void printHeapBoundary(const int arr[], int n, int activeSize) {
    std::cout << "[";
    for (int i = 0; i < activeSize; ++i) {
        std::cout << arr[i] << (i + 1 < activeSize ? " " : "");
    }
    std::cout << " | ";
    for (int i = activeSize; i < n; ++i) {
        std::cout << arr[i] << (i + 1 < n ? " " : "");
    }
    std::cout << "]\n";
}

// Standard array printer
void printArray(const int arr[], int n) {
    std::cout << "[";
    for (int i = 0; i < n; ++i) {
        std::cout << arr[i] << (i + 1 < n ? ", " : "");
    }
    std::cout << "]\n";
}

// Performs heap sort in ascending order
void heapSort(int arr[], int n) {
    if (n <= 1) return;

    // Step 1: Build the initial max-heap once
    buildMaxHeap(arr, n);
    std::cout << "Initial Built Max-Heap: ";
    printArray(arr, n);
    std::cout << "--------------------------------------------------------\n";

    // Step 2: Repeatedly extract root and place at the end of active heap
    for (int i = n - 1; i > 0; --i) {
        // Swap active root with end of active heap
        std::swap(arr[0], arr[i]);
        std::cout << "After swap root with index " << i << ":\n  ";
        printHeapBoundary(arr, n, i);

        // Restore heap on active heap only (size = i)
        maxHeapify(arr, i, 0);
        std::cout << "After maxHeapify at index 0 (active size=" << i << "):\n  ";
        printHeapBoundary(arr, n, i);
    }
}

int main() {
    std::cout << "====================================================\n";
    std::cout << "              TASK 2: HEAP SORT TRACE               \n";
    std::cout << "====================================================\n\n";

    // Test 1: Lab primary array
    int arr1[] = {35, 12, 43, 8, 51, 27, 19};
    int n1 = sizeof(arr1) / sizeof(arr1[0]);
    std::cout << "--- Sorting Primary Array ---\nInitial: ";
    printArray(arr1, n1);
    heapSort(arr1, n1);
    std::cout << "Sorted Final Output: ";
    printArray(arr1, n1);
    std::cout << "\n";

    // Test 2: Already sorted array
    int arr2[] = {5, 10, 15, 20, 25};
    int n2 = sizeof(arr2) / sizeof(arr2[0]);
    std::cout << "--- Sorting Already Sorted Array ---\nInitial: ";
    printArray(arr2, n2);
    heapSort(arr2, n2);
    std::cout << "Sorted Final Output: ";
    printArray(arr2, n2);
    std::cout << "\n";

    // Test 3: Reverse-sorted array
    int arr3[] = {50, 40, 30, 20, 10};
    int n3 = sizeof(arr3) / sizeof(arr3[0]);
    std::cout << "--- Sorting Reverse-Sorted Array ---\nInitial: ";
    printArray(arr3, n3);
    heapSort(arr3, n3);
    std::cout << "Sorted Final Output: ";
    printArray(arr3, n3);
    std::cout << "\n";

    // Test 4: Repeated values array
    int arr4[] = {12, 5, 12, 8, 5, 12};
    int n4 = sizeof(arr4) / sizeof(arr4[0]);
    std::cout << "--- Sorting Repeated Values Array ---\nInitial: ";
    printArray(arr4, n4);
    heapSort(arr4, n4);
    std::cout << "Sorted Final Output: ";
    printArray(arr4, n4);
    std::cout << "\n";

    // Test 5: Boundary cases (n = 0 and n = 1)
    std::cout << "--- Boundary Cases ---\n";
    int arrEmpty[] = {};
    heapSort(arrEmpty, 0);
    std::cout << "Empty array handled safely.\n";

    int arrSingle[] = {99};
    heapSort(arrSingle, 1);
    std::cout << "Single element array: ";
    printArray(arrSingle, 1);

    return 0;
}