#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H
#include <cstddef>  // for size_t
#include <new>
#include <unordered_map>
#include <vector>

// Memory Pool Class
class MemoryPool {
public:
    explicit MemoryPool(size_t initial_size = 1024)
                : default_block_size(align_size(initial_size)),
                    allocation_count(0),
                    deallocation_count(0),
                    system_allocation_count(0),
                    reused_allocation_count(0) {}

    // Frees all blocks ever created by this pool.
    ~MemoryPool() {
        for (void* block : all_blocks) {
            ::operator delete(block);
        }
    }

    // Sets initial memory pool size for dynamic management for clients.
    void Initialize(size_t size) {
        default_block_size = align_size(size);
        if (default_block_size == 0) {
            return;
        }

        // Seed one reusable block only when the pool has no free block of this size.
        if (free_blocks[default_block_size].empty()) {
            void* block = ::operator new(default_block_size);
            all_blocks.push_back(block);
            free_blocks[default_block_size].push_back(block);
        }
    }

    // Allocates a block of memory of the requested size from the memory pool.
    void* allocate(size_t size) {
        size_t aligned = align_size(size);
        if (aligned == 0) {
            return nullptr;
        }

        allocation_count++;

        size_t block_size = aligned;
        if (default_block_size > block_size) {
            block_size = default_block_size;
        }

        auto& list = free_blocks[block_size];
        if (!list.empty()) {
            void* reused = list.back();
            list.pop_back();
            live_allocations[reused] = block_size;
            reused_allocation_count++;
            return reused;
        }

        // If no reusable block is available, create a new one.
        void* block = ::operator new(block_size);
        all_blocks.push_back(block);
        live_allocations[block] = block_size;
        system_allocation_count++;
        return block;
    }

    // Returns a previously allocated block of memory to the pool.
    void deallocate(void* ptr) {
        if (ptr == nullptr) {
            return;
        }

        auto it = live_allocations.find(ptr);
        if (it == live_allocations.end()) {
            return;
        }

        size_t block_size = it->second;
        live_allocations.erase(it);
        free_blocks[block_size].push_back(ptr);
        deallocation_count++;
    }

    size_t getAllocationCount() const {
        return allocation_count;
    }

    size_t getDeallocationCount() const {
        return deallocation_count;
    }

    size_t getSystemAllocationCount() const {
        return system_allocation_count;
    }

    size_t getReusedAllocationCount() const {
        return reused_allocation_count;
    }

    void resetStatistics() {
        allocation_count = 0;
        deallocation_count = 0;
        system_allocation_count = 0;
        reused_allocation_count = 0;
    }

private:
    static size_t align_size(size_t size) {
        const size_t alignment = alignof(std::max_align_t);
        if (size == 0) {
            return 0;
        }
        return (size + alignment - 1) / alignment * alignment;
    }

    size_t default_block_size;
    std::vector<void*> all_blocks;
    std::unordered_map<size_t, std::vector<void*>> free_blocks;
    std::unordered_map<void*, size_t> live_allocations;
    size_t allocation_count;
    size_t deallocation_count;
    size_t system_allocation_count;
    size_t reused_allocation_count;
};

// Shared memory pool used by sorting algorithms.
inline MemoryPool& GetSortingMemoryPool() {
    static MemoryPool pool;
    return pool;
}

#endif // MEMORY_POOL_H