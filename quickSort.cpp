#include <iostream>
#include "sorting_algorithms.h"

// Partition function for quicksort
int partition(std::vector<int>& arr, int low, int high) {
    int pivot = arr[high]; // Choosing the last element as pivot
    int i = low - 1; // Index of smaller element

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) { // If current element is smaller than or equal to pivot
            i++; // Increment index of smaller element
            std::swap(arr[i], arr[j]); // Swap
        }
    }
    std::swap(arr[i + 1], arr[high]); // Swap the pivot element with the element at index i + 1
    return i + 1; // Return the partitioning index
}

// QuickSort with depth-limit fallback to heapsort
void quickSort(std::vector<int>& arr, int low, int high, int max_depth) {
    if (low >= high) {
        return;
    }

    if (max_depth <= 0) {
        heap_sort(arr, low, high);
        return;
    }

    int pivot_index = partition(arr, low, high);
    quickSort(arr, low, pivot_index - 1, max_depth - 1);
    quickSort(arr, pivot_index + 1, high, max_depth - 1);
}