#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>

// Shared buffer for producer-consumer communication
std::queue<int> buffer;
std::mutex mtx;
std::condition_variable cv;

// Producer function
void producer() {
    for (int i = 0; i < 10; ++i) {
        std::unique_lock<std::mutex> lock(mtx);
        buffer.push(i);
        std::cout << "Produced: " << i << std::endl;
        cv.notify_one(); // Notify consumer
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

// Consumer function
void consumer() {
    for (int i = 0; i < 10; ++i) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, []{ return !buffer.empty(); }); // Wait for producer
        int value = buffer.front();
        buffer.pop();
        std::cout << "Consumed: " << value << std::endl;
        lock.unlock();
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

int main() {
    // Create producer and consumer threads
    std::thread producerThread(producer);
    std::thread consumerThread(consumer);

    // Wait for threads to finish
    producerThread.join();
    consumerThread.join();

    return 0;
}