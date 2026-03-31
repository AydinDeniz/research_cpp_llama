#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <mutex>

// Class to represent a logger
class Logger {
public:
    // Constructor to initialize the logger
    Logger(const std::string& logFile) : logFile_(logFile) {}

    // Function to log a message
    void log(const std::string& message) {
        std::lock_guard<std::mutex> lock(mutex_);
        std::ofstream logFile(logFile_, std::ios::app);
        logFile << message << std::endl;
    }

private:
    // Log file
    std::string logFile_;
    // Mutex
    std::mutex mutex_;
};

// Function to test the logger
void testLogger(Logger& logger, const std::string& message) {
    for (int i = 0; i < 10; i++) {
        logger.log(message);
    }
}

int main() {
    // Create a logger
    Logger logger("log.txt");

    // Create multiple threads to test the logger
    std::thread thread1(testLogger, std::ref(logger), "Thread 1");
    std::thread thread2(testLogger, std::ref(logger), "Thread 2");
    std::thread thread3(testLogger, std::ref(logger), "Thread 3");

    // Wait for the threads to finish
    thread1.join();
    thread2.join();
    thread3.join();

    return 0;
}