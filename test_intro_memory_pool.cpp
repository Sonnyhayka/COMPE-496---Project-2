#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "memory_pool.h"
#include "sorting_algorithms.h"

namespace {

bool is_sorted_non_decreasing(const std::vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i - 1] > arr[i]) {
            return false;
        }
    }
    return true;
}

std::vector<int> vector_from_pool(const std::vector<int>& source, MemoryPool& pool) {
    if (source.empty()) {
        return {};
    }

    size_t bytes = source.size() * sizeof(int);
    int* raw = static_cast<int*>(pool.allocate(bytes));

    if (raw == nullptr) {
        return {};
    }

    for (size_t i = 0; i < source.size(); ++i) {
        raw[i] = source[i];
    }

    std::vector<int> out(raw, raw + source.size());
    pool.deallocate(raw);
    return out;
}

bool run_case(const std::string& name, const std::vector<int>& input, MemoryPool& pool) {
    std::vector<int> arr = vector_from_pool(input, pool);
    introsort(arr, 0, static_cast<int>(arr.size()) - 1);

    bool ok = is_sorted_non_decreasing(arr);
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << " (n=" << arr.size() << ")\n";
    return ok;
}

std::vector<int> make_random_array(size_t n, int min_value, int max_value) {
    std::vector<int> arr(n);
    for (size_t i = 0; i < n; ++i) {
        arr[i] = min_value + std::rand() % (max_value - min_value + 1);
    }
    return arr;
}

std::vector<int> make_sorted_array(size_t n) {
    std::vector<int> arr(n);
    for (size_t i = 0; i < n; ++i) {
        arr[i] = static_cast<int>(i);
    }
    return arr;
}

std::vector<int> make_duplicate_array(size_t n, int distinct_values) {
    std::vector<int> arr(n);
    for (size_t i = 0; i < n; ++i) {
        arr[i] = static_cast<int>(i % distinct_values);
    }
    std::mt19937 gen(static_cast<unsigned int>(std::time(nullptr)));
    std::shuffle(arr.begin(), arr.end(), gen);
    return arr;
}

} // namespace

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    MemoryPool& pool = GetSortingMemoryPool();
    pool.Initialize(1024);
    pool.resetStatistics();

    int passed = 0;
    int total = 0;

    std::vector<int> small = {9, 3, 5, 1, 4, 8, 2};
    total++; passed += run_case("Small array (5-10 elements)", small, pool);

    std::vector<int> large_random = make_random_array(2000, -10000, 10000);
    total++; passed += run_case("Large random array (2000 elements)", large_random, pool);

    std::vector<int> duplicates = make_duplicate_array(1200, 8);
    total++; passed += run_case("Large array with duplicates", duplicates, pool);

    std::vector<int> shuffled = make_sorted_array(1000);
    std::mt19937 gen(static_cast<unsigned int>(std::time(nullptr)));
    std::shuffle(shuffled.begin(), shuffled.end(), gen);
    total++; passed += run_case("Randomly shuffled array", shuffled, pool);

    std::vector<int> empty;
    total++; passed += run_case("Edge case: empty array", empty, pool);

    std::vector<int> single = {42};
    total++; passed += run_case("Edge case: single element", single, pool);

    std::vector<int> already_sorted = make_sorted_array(1500);
    total++; passed += run_case("Edge case: already sorted", already_sorted, pool);

    std::vector<int> many_duplicates(1500, 7);
    total++; passed += run_case("Edge case: all duplicate values", many_duplicates, pool);

    std::cout << "\nSummary: " << passed << "/" << total << " tests passed\n";

    std::cout << "Memory Pool Statistics\n";
    std::cout << "  allocate() calls:" << pool.getAllocationCount() << "\n";
    std::cout << "  deallocate() calls:" << pool.getDeallocationCount() << "\n";
    std::cout << "  New system allocations:" << pool.getSystemAllocationCount() << "\n";
    std::cout << "  Reused pool blocks: " << pool.getReusedAllocationCount() << "\n";

    if (pool.getAllocationCount() > 0) {
        double reuse_rate = (100.0 * static_cast<double>(pool.getReusedAllocationCount())) /
                            static_cast<double>(pool.getAllocationCount());
        std::cout << "  Reuse rate:            " << reuse_rate << "%\n";
    }

    return (passed == total) ? 0 : 1;
}
