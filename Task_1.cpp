// Name: Muhammad Hissan Saqib
// CMS: 543530
// Section: BSCS-15-D

#include <iostream>
#include <utility>

// Restores max-heap property at index i in an array of size n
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

// Builds a max-heap in bottom-up manner starting from the last non-leaf node
void buildMaxHeap(int arr[], int n) {
    if (n <= 1) return;
    for (int i = (n / 2) - 1; i >= 0; --i) {
        maxHeapify(arr, n, i);
    }
}

// Helper function to print array contents
void printArray(const int arr[], int n) {
    std::cout << "[";
    for (int i = 0; i < n; ++i) {
        std::cout << arr[i] << (i + 1 < n ? ", " : "");
    }
    std::cout << "]\n";
}

// Verifies parent-child property at every non-leaf node
bool verifyMaxHeap(const int arr[], int n) {
    if (n <= 1) {
        std::cout << "  (Array has " << n << " element(s) -> trivially a valid max-heap)\n";
        return true;
    }

    bool isValid = true;
    for (int i = 0; i <= (n / 2) - 1; ++i) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        std::cout << "  Node index " << i << " (val=" << arr[i] << "): ";
        if (left < n) {
            std::cout << "LeftChild=" << arr[left] << " ";
            if (arr[i] < arr[left]) isValid = false;
        }
        if (right < n) {
            std::cout << "RightChild=" << arr[right] << " ";
            if (arr[i] < arr[right]) isValid = false;
        }

        if (isValid) {
            std::cout << "-> OK\n";
        } else {
            std::cout << "-> VIOLATION\n";
            return false;
        }
    }
    return isValid;
}

int main() {
    std::cout << "====================================================\n";
    std::cout << "       TASK 1: BUILDING AND VERIFYING A MAX-HEAP    \n";
    std::cout << "====================================================\n\n";

    // Primary test case from lab manual
    int primaryArr[] = {35, 12, 43, 8, 51, 27, 19};
    int n1 = sizeof(primaryArr) / sizeof(primaryArr[0]);

    std::cout << "--- Test 1: Given Array {35, 12, 43, 8, 51, 27, 19} ---\n";
    std::cout << "Initial array: ";
    printArray(primaryArr, n1);

    buildMaxHeap(primaryArr, n1);

    std::cout << "After buildMaxHeap: ";
    printArray(primaryArr, n1);
    std::cout << "Verifying parent >= children at non-leaf nodes:\n";
    bool valid1 = verifyMaxHeap(primaryArr, n1);
    std::cout << "Heap verification result: " << (valid1 ? "PASSED" : "FAILED") << "\n\n";

    // Boundary Test 1: Empty Array (n = 0)
    std::cout << "--- Test 2: Empty Array (n = 0) ---\n";
    int emptyArr[] = {};
    buildMaxHeap(emptyArr, 0);
    std::cout << "Empty array after build: ";
    printArray(emptyArr, 0);
    verifyMaxHeap(emptyArr, 0);
    std::cout << "Heap verification result: PASSED\n\n";

    // Boundary Test 2: Single Element (n = 1)
    std::cout << "--- Test 3: Single Element Array (n = 1) ---\n";
    int singleArr[] = {42};
    std::cout << "Initial: ";
    printArray(singleArr, 1);
    buildMaxHeap(singleArr, 1);
    std::cout << "After build: ";
    printArray(singleArr, 1);
    verifyMaxHeap(singleArr, 1);
    std::cout << "Heap verification result: PASSED\n\n";

    // Boundary Test 3: Array with Repeated Values
    std::cout << "--- Test 4: Repeated Values Array ---\n";
    int repeatedArr[] = {15, 30, 15, 45, 30, 45, 10};
    int n4 = sizeof(repeatedArr) / sizeof(repeatedArr[0]);
    std::cout << "Initial: ";
    printArray(repeatedArr, n4);
    buildMaxHeap(repeatedArr, n4);
    std::cout << "After build: ";
    printArray(repeatedArr, n4);
    std::cout << "Verifying non-leaf nodes:\n";
    bool valid4 = verifyMaxHeap(repeatedArr, n4);
    std::cout << "Heap verification result: " << (valid4 ? "PASSED" : "FAILED") << "\n";

    return 0;
}