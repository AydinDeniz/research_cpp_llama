#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <chrono>

// Struct to represent a producer-consumer system
struct ProducerConsumerSystem {
    std::queue<int> queue_;
    std::mutex mutex_;
    std::condition_variable condition_;
    bool stop_ = false;
    size_t producerCount_ = 0;
    size_t consumerCount_ = 0;
    size_t producedItems_ = 0;
    size_t consumedItems_ = 0;
};

// Function to produce items
void produce(ProducerConsumerSystem& system, size_t producerId) {
    while (!system.stop_) {
        int item = producerId * 1000 + system.producerCount_++;
        {
            std::unique_lock<std::mutex> lock(system.mutex_);
            system.queue_.push(item);
        }
        system.condition_.notify_one();
        system.producedItems_++;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

// Function to consume items
void consume(ProducerConsumerSystem& system, size_t consumerId) {
    while (!system.stop_) {
        int item;
        {
            std::unique_lock<std::mutex> lock(system.mutex_);
            system.condition_.wait(lock, [&system] { return !system.queue_.empty() || system.stop_; });
            if (system.stop_) {
                return;
            }
            item = system.queue_.front();
            system.queue_.pop();
        }
        system.consumedItems_++;
        std::cout << "Consumer " << consumerId << " consumed item " << item << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

// Function to monitor throughput statistics
void monitorThroughput(ProducerConsumerSystem& system) {
    while (!system.stop_) {
        std::cout << "Produced items: " << system.producedItems_ << std::endl;
        std::cout << "Consumed items: " << system.consumedItems_ << std::endl;
        std::cout << "Queue size: " << system.queue_.size() << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

int main() {
    ProducerConsumerSystem system;

    // Create producer threads
    size_t producerCount = 5;
    std::vector<std::thread> producerThreads;
    for (size_t i = 0; i < producerCount; ++i) {
        producerThreads.emplace_back(produce, std::ref(system), i);
    }

    // Create consumer threads
    size_t consumerCount = 3;
    std::vector<std::thread> consumerThreads;
    for (size_t i = 0; i < consumerCount; ++i) {
        consumerThreads.emplace_back(consume, std::ref(system), i);
    }

    // Create a thread to monitor throughput statistics
    std::thread monitorThread(monitorThroughput, std::ref(system));

    // Run the system for 10 seconds
    std::this_thread::sleep_for(std::chrono::seconds(10));

    // Stop the system
    system.stop_ = true;
    system.condition_.notify_all();

    // Join all threads
    for (auto& thread : producerThreads) {
        thread.join();
    }
    for (auto& thread : consumerThreads) {
        thread.join();
    }
    monitorThread.join();

    return 0;
}