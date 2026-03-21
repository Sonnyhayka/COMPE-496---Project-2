#include <cmath>
#include "sorting_algorithms.h"
#include "memory_pool.h"

namespace {
const int INSERTION_SORT_THRESHOLD = 16;
}

void introsort_util(std::vector<int>& arr, int low, int high, int max_depth) {
	if (low >= high) {
		return;
	}
    // If the size of the partition is small, use insertion sort
	int size = high - low + 1;
	if (size <= INSERTION_SORT_THRESHOLD) {
		intertsionSort(arr, low, high);
		return;
	}
    // If the recursion depth exceeds the limit, use heapsort
	if (max_depth <= 0) {
		heap_sort(arr, low, high);
		return;
	}
    // Otherwise, perform quicksort partitioning
	int pivot_index = partition(arr, low, high);
	introsort_util(arr, low, pivot_index - 1, max_depth - 1);
	introsort_util(arr, pivot_index + 1, high, max_depth - 1);
}
// Main Introsort function
void introsort(std::vector<int>& arr, int low, int high) {
    // Handle edge cases: empty array or invalid indices
	if (arr.empty() || low >= high || low < 0 || high >= static_cast<int>(arr.size())) {
		return;
	}
    // Calculate the maximum depth for recursion based on the size of the array
	int n = high - low + 1;
	GetSortingMemoryPool().Initialize(static_cast<size_t>(n) * sizeof(int));
	int max_depth = 2 * static_cast<int>(std::log2(n));
	introsort_util(arr, low, high, max_depth);
}

