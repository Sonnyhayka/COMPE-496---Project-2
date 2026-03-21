#include <iostream>
#include "sorting_algorithms.h"
#include "memory_pool.h"

// Insertion Sort function
void intertsionSort(std::vector<int>& arr,int low,int high) {
    for (int i = low + 1; i <= high; i++) {
        int key = arr[i];
        int j = i - 1;

        // Move elements of arr[low..i-1], that are greater than key,
        // to one position ahead of their current position
        while (j >= low && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}