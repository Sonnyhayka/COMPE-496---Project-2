#include <iostream>
#include "sorting_algorithms.h"
#include "memory_pool.h"

// Heapify function for heapsort
void heapify(std::vector<int>& arr, int n, int i) {
    int largest = i; // Initialize largest as root
    int left = 2 * i + 1; // left child index
    int right = 2 * i + 2; // right child index

    // If left child is larger than root
    if (left < n && arr[left] > arr[largest])
        largest = left;

    // If right child is larger than largest so far
    if (right < n && arr[right] > arr[largest])
        largest = right;

    // If largest is not root
    if (largest != i) {
        std::swap(arr[i], arr[largest]); // Swap

        // Recursively heapify the affected sub-tree
        heapify(arr, n, largest);
    }
}

// HeapSort for a subarray range [low, high]
void heap_sort(std::vector<int>& arr, int low, int high) {
    if (low >= high) {
        return;
    }

    int n = high - low + 1;
    MemoryPool& pool = GetSortingMemoryPool();
    int* temp = static_cast<int*>(pool.allocate(static_cast<size_t>(n) * sizeof(int)));
    if (temp == nullptr) {
        return;
    }

    for (int i = 0; i < n; ++i) {
        temp[i] = arr[low + i];
    }

    auto sift_down = [&](int length, int root) {
        int current = root;
        while (true) {
            int largest = current;
            int left = 2 * current + 1;
            int right = 2 * current + 2;

            if (left < length && temp[left] > temp[largest]) {
                largest = left;
            }

            if (right < length && temp[right] > temp[largest]) {
                largest = right;
            }

            if (largest == current) {
                break;
            }

            std::swap(temp[current], temp[largest]);
            current = largest;
        }
    };

    for (int i = n / 2 - 1; i >= 0; --i) {
        sift_down(n, i);
    }

    for (int i = n - 1; i > 0; --i) {
        std::swap(temp[0], temp[i]);
        sift_down(i, 0);
    }

    for (int i = 0; i < n; ++i) {
        arr[low + i] = temp[i];
    }

    pool.deallocate(temp);
}