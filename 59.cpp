#include <iostream>
#include <thread>
#include <atomic>
#include <vector>

// Struct to represent a lock-free circular buffer
struct LockFreeCircularBuffer {
    std::atomic<size_t> head_;
    std::atomic<size_t> tail_;
    std::atomic<size_t> size_;
    std::vector<int> buffer_;

    LockFreeCircularBuffer(size_t size) : head_(0), tail_(0), size_(size), buffer_(size) {}

    // Function to enqueue an item into the buffer
    bool enqueue(int item) {
        size_t tail = tail_.load(std::memory_order_relaxed);
        size_t nextTail = (tail + 1) % size_;
        if (nextTail == head_.load(std::memory_order_acquire)) {
            return false; // Buffer is full
        }
        buffer_[tail] = item;
        tail_.store(nextTail, std::memory_order_release);
        return true;
    }

    // Function to dequeue an item from the buffer
    bool dequeue(int& item) {
        size_t head = head_.load(std::memory_order_relaxed);
        if (head == tail_.load(std::memory_order_acquire)) {
            return false; // Buffer is empty
        }
        item = buffer_[head];
        head_.store((head + 1) % size_, std::memory_order_release);
        return true;
    }
};

// Function to produce items and enqueue them into the buffer
void produce(LockFreeCircularBuffer& buffer) {
    for (int i = 0; i < 100000; ++i) {
        while (!buffer.enqueue(i)) {
            std::this_thread::yield();
        }
    }
}

// Function to consume items and dequeue them from the buffer
void consume(LockFreeCircularBuffer& buffer) {
    int item;
    for (int i = 0; i < 100000; ++i) {
        while (!buffer.dequeue(item)) {
            std::this_thread::yield();
        }
        std::cout << "Consumed item: " << item << std::endl;
    }
}

int main() {
    LockFreeCircularBuffer buffer(1024);

    // Create a producer thread
    std::thread producerThread(produce, std::ref(buffer));

    // Create a consumer thread
    std::thread consumerThread(consume, std::ref(buffer));

    // Wait for both threads to finish
    producerThread.join();
    consumerThread.join();

    return 0;
}