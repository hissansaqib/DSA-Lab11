// Name: Muhammad Hissan Saqib
// CMS: 543530
// Section: BSCS-15-D

#include <iostream>
#include <iomanip>

struct Job {
    int id;
    int priority;
};

// Sifts an element up to restore the max-heap property after insertion
void siftUp(Job heap[], int index) {
    int current = index;
    while (current > 0) {
        int parent = (current - 1) / 2;
        if (heap[current].priority > heap[parent].priority) {
            // Swap whole Job records
            Job temp = heap[current];
            heap[current] = heap[parent];
            heap[parent] = temp;
            current = parent;
        } else {
            break;
        }
    }
}

// Sifts the root element down to restore max-heap property after removal
void siftDown(Job heap[], int size, int index) {
    int current = index;
    while (true) {
        int left = 2 * current + 1;
        int right = 2 * current + 2;
        int largest = current;

        if (left < size && heap[left].priority > heap[largest].priority) {
            largest = left;
        }
        if (right < size && heap[right].priority > heap[largest].priority) {
            largest = right;
        }

        if (largest != current) {
            Job temp = heap[current];
            heap[current] = heap[largest];
            heap[largest] = temp;
            current = largest;
        } else {
            break;
        }
    }
}

// Inserts a job into the priority queue. Returns false if queue is full.
bool insertJob(Job heap[], int& size, int capacity, Job item) {
    if (size >= capacity) {
        return false;
    }
    heap[size] = item;
    siftUp(heap, size);
    size++;
    return true;
}

// Retrieves highest priority job without removing it. Returns false if empty.
bool peekJob(const Job heap[], int size, Job& item) {
    if (size == 0) {
        return false;
    }
    item = heap[0];
    return true;
}

// Removes and returns highest priority job. Returns false if empty.
bool removeJob(Job heap[], int& size, Job& item) {
    if (size == 0) {
        return false;
    }
    item = heap[0];
    heap[0] = heap[size - 1];
    size--;
    if (size > 0) {
        siftDown(heap, size, 0);
    }
    return true;
}

// Displays jobs currently in heap-array order (not service order)
void displayQueue(const Job heap[], int size) {
    if (size == 0) {
        std::cout << "[Queue is currently empty]\n";
        return;
    }
    std::cout << "Heap Array Order (Note: internal tree order, not service order):\n";
    std::cout << std::left << std::setw(8) << "Index" 
              << std::setw(12) << "Job ID" 
              << std::setw(10) << "Priority" << "\n";
    std::cout << "------------------------------------\n";
    for (int i = 0; i < size; ++i) {
        std::cout << std::left << std::setw(8) << i 
                  << std::setw(12) << heap[i].id 
                  << std::setw(10) << heap[i].priority << "\n";
    }
}

// Executes the exact required test sequence specified in the lab manual
void runAutomatedTestSequence() {
    const int CAPACITY = 20;
    Job pq[CAPACITY];
    int size = 0;
    Job item;

    std::cout << "\n======================================================\n";
    std::cout << "      RUNNING REQUIRED AUTOMATED TEST SEQUENCE        \n";
    std::cout << "======================================================\n\n";

    // 1. Insert (101, 3), (102, 5), (103, 1), (104, 4)
    std::cout << "[1] Inserting initial jobs: (101, 3), (102, 5), (103, 1), (104, 4)...\n";
    insertJob(pq, size, CAPACITY, {101, 3});
    insertJob(pq, size, CAPACITY, {102, 5});
    insertJob(pq, size, CAPACITY, {103, 1});
    insertJob(pq, size, CAPACITY, {104, 4});
    displayQueue(pq, size);
    std::cout << "Current queue size: " << size << "\n\n";

    // 2. Peek
    std::cout << "[2] Executing Peek:\n";
    if (peekJob(pq, size, item)) {
        std::cout << "  Peeked Job -> ID: " << item.id << ", Priority: " << item.priority << "\n";
    }
    std::cout << "  Queue size after peek: " << size << " (Verified: Size remains unchanged)\n\n";

    // 3. Remove
    std::cout << "[3] Executing Remove:\n";
    if (removeJob(pq, size, item)) {
        std::cout << "  Removed Job -> ID: " << item.id << ", Priority: " << item.priority << "\n";
    }
    displayQueue(pq, size);
    std::cout << "Current queue size: " << size << "\n\n";

    // 4. Insert (105, 6)
    std::cout << "[4] Inserting Job (105, 6)...\n";
    insertJob(pq, size, CAPACITY, {105, 6});
    displayQueue(pq, size);
    std::cout << "Current queue size: " << size << "\n\n";

    // 5. Remove all remaining jobs and verify service order
    std::cout << "[5] Removing all remaining jobs (Verifying Service Order):\n";
    int step = 1;
    while (size > 0) {
        removeJob(pq, size, item);
        std::cout << "  Service Step " << step++ << ": Processed Job ID=" << item.id 
                  << " with Priority=" << item.priority << "\n";
    }
    std::cout << "All jobs processed. Final queue size: " << size << "\n\n";

    // 6. Test empty queue operations
    std::cout << "[6] Testing Empty-Queue Operations:\n";
    if (!peekJob(pq, size, item)) {
        std::cout << "  Peek on empty queue safely returned false.\n";
    }
    if (!removeJob(pq, size, item)) {
        std::cout << "  Remove on empty queue safely returned false.\n";
    }
    std::cout << "\n";

    // 7. Attempt insertion beyond capacity
    std::cout << "[7] Testing Insertion Beyond Capacity:\n";
    std::cout << "  Filling queue to maximum capacity (" << CAPACITY << " items)...\n";
    for (int i = 1; i <= CAPACITY; ++i) {
        insertJob(pq, size, CAPACITY, {200 + i, i * 10});
    }
    std::cout << "  Queue reached size: " << size << " / " << CAPACITY << "\n";
    std::cout << "  Attempting 21st insertion {999, 9999}...\n";
    bool success = insertJob(pq, size, CAPACITY, {999, 9999});
    if (!success) {
        std::cout << "  Insertion beyond capacity safely rejected (returned false).\n";
    } else {
        std::cout << "  ERROR: Overflow check failed!\n";
    }
    std::cout << "======================================================\n\n";
}

int main() {
    const int CAPACITY = 20;
    Job priorityQueue[CAPACITY];
    int size = 0;

    int choice = 0;
    while (choice != 6) {
        std::cout << "======================================\n";
        std::cout << "   JOB PRIORITY QUEUE MENU (CAP: 20)  \n";
        std::cout << "======================================\n";
        std::cout << "1. Insert Job\n";
        std::cout << "2. Peek Highest Priority Job\n";
        std::cout << "3. Remove (Serve) Highest Priority Job\n";
        std::cout << "4. Display Queue (Heap Order)\n";
        std::cout << "5. Run Lab Automated Test Sequence\n";
        std::cout << "6. Exit\n";
        std::cout << "Enter your choice (1-6): ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            continue;
        }

        if (choice == 1) {
            Job newJob;
            std::cout << "Enter Job ID (integer): ";
            std::cin >> newJob.id;
            std::cout << "Enter Priority (higher number = higher priority): ";
            std::cin >> newJob.priority;

            if (insertJob(priorityQueue, size, CAPACITY, newJob)) {
                std::cout << "SUCCESS: Job (" << newJob.id << ", " << newJob.priority << ") inserted.\n";
            } else {
                std::cout << "ERROR: Priority queue is full (capacity " << CAPACITY << " reached).\n";
            }
        } else if (choice == 2) {
            Job peeked;
            if (peekJob(priorityQueue, size, peeked)) {
                std::cout << "PEEK: Job ID = " << peeked.id << ", Priority = " << peeked.priority << "\n";
                std::cout << "(Queue size remains " << size << ")\n";
            } else {
                std::cout << "Queue is empty. Nothing to peek.\n";
            }
        } else if (choice == 3) {
            Job removed;
            if (removeJob(priorityQueue, size, removed)) {
                std::cout << "SERVICED: Job ID = " << removed.id << ", Priority = " << removed.priority << "\n";
            } else {
                std::cout << "Queue is empty. Nothing to remove.\n";
            }
        } else if (choice == 4) {
            displayQueue(priorityQueue, size);
        } else if (choice == 5) {
            runAutomatedTestSequence();
        } else if (choice == 6) {
            std::cout << "Exiting Priority Queue program. Goodbye!\n";
        } else {
            std::cout << "Invalid choice. Please select 1 through 6.\n";
        }
        std::cout << "\n";
    }

    return 0;
}