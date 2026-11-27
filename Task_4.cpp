// Name: Muhammad Hissan Saqib
// CMS: 543530
// Section: BSCS-15-D

#include <iostream>
#include <utility>

// Helper function to print an array
void printArray(const int arr[], int n) {
    std::cout << "[";
    for (int i = 0; i < n; ++i) {
        std::cout << arr[i] << (i + 1 < n ? ", " : "");
    }
    std::cout << "]";
}

// Standard ascending Bubble Sort: runs fixed n - 1 passes
void bubbleSort(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;

    std::cout << "\n--- Standard Bubble Sort ---\nInitial: ";
    printArray(arr, n);
    std::cout << "\n";

    if (n <= 1) {
        std::cout << "Array has " << n << " element(s). No sorting needed.\n";
        std::cout << "Total Comparisons: 0 | Total Swaps: 0\n";
        return;
    }

    for (int pass = 1; pass <= n - 1; ++pass) {
        for (int j = 0; j < n - pass; ++j) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swaps++;
            }
        }
        std::cout << "Pass " << pass << ": ";
        printArray(arr, n);
        std::cout << "\n";
    }

    std::cout << "Total Comparisons: " << comparisons << " | Total Swaps: " << swaps << "\n";
}

// Optimized ascending Bubble Sort: stops early if a pass causes no swaps
void bubbleSortOptimized(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;
    int passCount = 0;

    std::cout << "\n--- Optimized Bubble Sort ---\nInitial: ";
    printArray(arr, n);
    std::cout << "\n";

    if (n <= 1) {
        std::cout << "Array has " << n << " element(s). No sorting needed.\n";
        std::cout << "Passes executed: 0 | Total Comparisons: 0 | Total Swaps: 0\n";
        return;
    }

    for (int pass = 1; pass <= n - 1; ++pass) {
        bool swapped = false;
        passCount++;

        for (int j = 0; j < n - pass; ++j) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swaps++;
                swapped = true;
            }
        }

        std::cout << "Pass " << pass << ": ";
        printArray(arr, n);
        std::cout << "\n";

        // If no two elements were swapped by inner loop, array is sorted
        if (!swapped) {
            std::cout << ">> Early termination triggered at Pass " << pass 
                      << " (Array fully sorted with zero swaps in this pass).\n";
            break;
        }
    }

    std::cout << "Passes executed: " << passCount 
              << " | Total Comparisons: " << comparisons 
              << " | Total Swaps: " << swaps << "\n";
}

// Helper to run both algorithms on fresh copies of an array
void testBothVersions(const int original[], int n, const std::string& testLabel) {
    std::cout << "========================================================\n";
    std::cout << "TEST CASE: " << testLabel << "\n";
    std::cout << "========================================================";

    // Fresh copy for standard bubble sort
    int* copy1 = new int[n];
    for (int i = 0; i < n; ++i) copy1[i] = original[i];
    bubbleSort(copy1, n);
    delete[] copy1;

    // Fresh copy for optimized bubble sort
    int* copy2 = new int[n];
    for (int i = 0; i < n; ++i) copy2[i] = original[i];
    bubbleSortOptimized(copy2, n);
    delete[] copy2;

    std::cout << "\n";
}

int main() {
    std::cout << "====================================================\n";
    std::cout << "         TASK 4: BUBBLE SORT COMPARISON             \n";
    std::cout << "====================================================\n\n";

    // Required Test Array 1: Partially unsorted
    int a1[] = {5, 1, 4, 2, 8};
    testBothVersions(a1, 5, "Partially Unsorted {5, 1, 4, 2, 8}");

    // Required Test Array 2: Already sorted
    int a2[] = {1, 2, 4, 5, 8};
    testBothVersions(a2, 5, "Already Sorted {1, 2, 4, 5, 8}");

    // Required Test Array 3: Reverse sorted
    int a3[] = {8, 5, 4, 2, 1};
    testBothVersions(a3, 5, "Reverse Sorted {8, 5, 4, 2, 1}");

    // Boundary Test: Repeated values
    int a4[] = {4, 2, 4, 1, 2};
    testBothVersions(a4, 5, "Repeated Values {4, 2, 4, 1, 2}");

    // Boundary Tests: n = 0 and n = 1
    int aEmpty[] = {};
    testBothVersions(aEmpty, 0, "Empty Array (n = 0)");

    int aSingle[] = {42};
    testBothVersions(aSingle, 1, "Single Element (n = 1)");

    return 0;
}