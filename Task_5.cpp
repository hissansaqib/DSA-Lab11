// Name: Muhammad Hissan Saqib
// CMS: 543530
// Section: BSCS-15-D

#include <iostream>
#include <iomanip>
#include <utility>
#include <string>

// Helper function to print an array
void printArray(const int arr[], int n) {
    std::cout << "[";
    for (int i = 0; i < n; ++i) {
        std::cout << arr[i] << (i + 1 < n ? ", " : "");
    }
    std::cout << "]";
}

// Normal Bubble Sort: records comparisons and swaps
void normalBubbleSort(int arr[], int n, int& comparisons, int& swaps) {
    comparisons = 0;
    swaps = 0;
    for (int pass = 1; pass <= n - 1; ++pass) {
        for (int j = 0; j < n - pass; ++j) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swaps++;
            }
        }
    }
}

// Optimized Bubble Sort: records comparisons, swaps, and pass count
void optimizedBubbleSort(int arr[], int n, int& comparisons, int& swaps, int& passes) {
    comparisons = 0;
    swaps = 0;
    passes = 0;
    for (int pass = 1; pass <= n - 1; ++pass) {
        bool swapped = false;
        passes++;
        for (int j = 0; j < n - pass; ++j) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// Selection Sort: finds minimum in unsorted portion and swaps into position i
void selectionSort(int arr[], int n, int& comparisons, int& swaps) {
    comparisons = 0;
    swaps = 0;

    std::cout << "\n--- Selection Sort Pass Trace ---\nInitial: ";
    printArray(arr, n);
    std::cout << "\n";

    if (n <= 1) {
        std::cout << "Array has " << n << " element(s). No passes needed.\n";
        return;
    }

    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;

        for (int j = i + 1; j < n; ++j) {
            comparisons++;
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        // Swap only if the minimum element is located at a different index
        if (minIndex != i) {
            std::swap(arr[i], arr[minIndex]);
            swaps++;
            std::cout << "Pass " << (i + 1) << " (Swapped index " << i 
                      << " and " << minIndex << "): ";
        } else {
            std::cout << "Pass " << (i + 1) << " (Min already at index " << i 
                      << ", no swap): ";
        }
        printArray(arr, n);
        std::cout << "\n";
    }
}

// Runs benchmark comparing all 3 sorting algorithms on identical datasets
void runComparisonBenchmark(const int original[], int n, const std::string& datasetName) {
    // 1. Selection Sort
    int* arrSel = new int[n];
    for (int i = 0; i < n; ++i) arrSel[i] = original[i];
    int selComps = 0, selSwaps = 0;
    std::cout << "\n========================================================";
    std::cout << "\nDATASET: " << datasetName << "\n";
    std::cout << "========================================================";
    selectionSort(arrSel, n, selComps, selSwaps);

    // 2. Normal Bubble Sort
    int* arrNorm = new int[n];
    for (int i = 0; i < n; ++i) arrNorm[i] = original[i];
    int normComps = 0, normSwaps = 0;
    normalBubbleSort(arrNorm, n, normComps, normSwaps);

    // 3. Optimized Bubble Sort
    int* arrOpt = new int[n];
    for (int i = 0; i < n; ++i) arrOpt[i] = original[i];
    int optComps = 0, optSwaps = 0, optPasses = 0;
    optimizedBubbleSort(arrOpt, n, optComps, optSwaps, optPasses);

    // Summary Table for Dataset
    std::cout << "\n--- Operation Counts Summary for " << datasetName << " ---\n";
    std::cout << std::left << std::setw(26) << "Algorithm" 
              << std::setw(15) << "Comparisons" 
              << std::setw(12) << "Swaps" << "\n";
    std::cout << "-----------------------------------------------------\n";
    std::cout << std::left << std::setw(26) << "Normal Bubble Sort" 
              << std::setw(15) << normComps 
              << std::setw(12) << normSwaps << "\n";
    std::cout << std::left << std::setw(26) << "Optimized Bubble Sort" 
              << std::setw(15) << optComps 
              << std::setw(12) << optSwaps << "\n";
    std::cout << std::left << std::setw(26) << "Selection Sort" 
              << std::setw(15) << selComps 
              << std::setw(12) << selSwaps << "\n";
    std::cout << "-----------------------------------------------------\n";

    delete[] arrSel;
    delete[] arrNorm;
    delete[] arrOpt;
}

int main() {
    std::cout << "====================================================\n";
    std::cout << " TASK 5: SELECTION SORT AND ALGORITHM BENCHMARKING \n";
    std::cout << "====================================================\n";

    // Dataset 1: Lab unsorted array
    int d1[] = {5, 1, 4, 2, 8};
    runComparisonBenchmark(d1, 5, "{5, 1, 4, 2, 8} (Unsorted)");

    // Dataset 2: Already sorted array
    int d2[] = {1, 2, 4, 5, 8};
    runComparisonBenchmark(d2, 5, "{1, 2, 4, 5, 8} (Already Sorted)");

    // Dataset 3: Reverse sorted array
    int d3[] = {8, 5, 4, 2, 1};
    runComparisonBenchmark(d3, 5, "{8, 5, 4, 2, 1} (Reverse Sorted)");

    // Dataset 4: Repeated values
    int d4[] = {3, 1, 3, 2, 1};
    runComparisonBenchmark(d4, 5, "{3, 1, 3, 2, 1} (Repeated Values)");

    // Boundary Test Cases: n = 0 and n = 1
    std::cout << "\n========================================================";
    std::cout << "\nDATASET: Boundary Cases (n = 0 and n = 1)\n";
    std::cout << "========================================================";
    int c0 = 0, s0 = 0;
    int emptyArr[] = {};
    selectionSort(emptyArr, 0, c0, s0);
    std::cout << "Empty array handled safely. Comps: " << c0 << ", Swaps: " << s0 << "\n";

    int singleArr[] = {100};
    selectionSort(singleArr, 1, c0, s0);
    std::cout << "Single element array handled safely. Comps: " << c0 << ", Swaps: " << s0 << "\n";

    return 0;
}