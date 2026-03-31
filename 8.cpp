#include <iostream>
#include <cstddef>

class MemoryPool {
public:
    MemoryPool(size_t blockSize, size_t numBlocks)
        : blockSize_(blockSize), numBlocks_(numBlocks), freeList_(nullptr) {
        memory_ = new char[blockSize_ * numBlocks_];
        for (size_t i = 0; i < numBlocks_; ++i) {
            MemoryBlock* block = reinterpret_cast<MemoryBlock*>(memory_ + i * blockSize_);
            block->next = freeList_;
            freeList_ = block;
        }
    }

    ~MemoryPool() {
        delete[] memory_;
    }

    void* allocate() {
        if (freeList_ == nullptr) {
            return nullptr;
        }
        MemoryBlock* block = freeList_;
        freeList_ = block->next;
        return reinterpret_cast<void*>(block);
    }

    void deallocate(void* ptr) {
        MemoryBlock* block = reinterpret_cast<MemoryBlock*>(ptr);
        block->next = freeList_;
        freeList_ = block;
    }

private:
    struct MemoryBlock {
        MemoryBlock* next;
    };

    size_t blockSize_;
    size_t numBlocks_;
    char* memory_;
    MemoryBlock* freeList_;
};

int main() {
    MemoryPool pool(1024, 10);

    void* ptr1 = pool.allocate();
    void* ptr2 = pool.allocate();

    std::cout << "Allocated memory blocks: " << ptr1 << ", " << ptr2 << std::endl;

    pool.deallocate(ptr1);

    void* ptr3 = pool.allocate();

    std::cout << "Allocated memory block after deallocation: " << ptr3 << std::endl;

    return 0;
}