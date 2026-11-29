# COMPE 496 Project 2: Introsort with a Memory Pool

Introsort in C++ (quicksort that switches to heap sort when recursion gets too deep, and to insertion sort for small pieces). Heap sort gets its scratch buffer from a small memory pool that reuses freed blocks instead of asking the system every time.

## Build and run

You need g++ or clang++ with C++23 support.

```
g++ -std=c++23 -O2 -Wall -Wextra -Wpedantic \
  quickSort.cpp heapShort.cpp insertionSort.cpp introSort.cpp test_intro_memory_pool.cpp \
  -I. -o test_intro_memory_pool
./test_intro_memory_pool
```

The test program sorts a few arrays (small, large random, duplicates, shuffled, empty, single element, already sorted, all the same value), prints PASS or FAIL for each, then prints memory pool stats. It exits with 1 if any case fails.

## Usage

```cpp
#include "sorting_algorithms.h"

std::vector<int> v = {9, 3, 5, 1};
introsort(v, 0, static_cast<int>(v.size()) - 1);
```

## Files

- `introSort.cpp`, `quickSort.cpp`, `heapShort.cpp`, `insertionSort.cpp` the sorts
- `memory_pool.h` the memory pool
- `test_intro_memory_pool.cpp` the test program
