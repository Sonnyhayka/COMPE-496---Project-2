#ifndef SORTING_AlGORITHMS_H
#define SORTING_AlGORITHMS_H

#include <vector>
// Function prototypes for sorting algorithms
void intertsionSort(std::vector<int>& arr,int low,int high);

//Partition function for quicksort
int partition(std::vector<int>& arr, int low, int high);

//Quicksort function
void quickSort(std::vector<int>& arr, int low, int high, int max_depth);

// Heapify function for heapsort
void heapify(std::vector<int>& arr, int n, int i);

// HeapSort function
void heap_sort(std::vector<int>& arr, int low, int high);

 
// Introsort function
void introsort(std::vector<int>& arr, int low, int high);

 
// Introsort utility to handle depth switching
void introsort_util(std::vector<int>& arr, int low, int high, int max_depth);


#endif // SORTING_ALGORITHMS_H