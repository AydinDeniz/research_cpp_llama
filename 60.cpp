#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <fstream>

// Struct to represent a log message
struct LogMessage {
    std::string message;
    int threadId;
};

// Class to represent a shared log file
class SharedLogFile {
public:
    SharedLogFile(const std::string& filename) : filename_(filename) {}

    // Function to write a log message to the shared log file
    void writeLogMessage(const LogMessage& message) {
        std::unique_lock<std::mutex> lock(mutex_);
        logQueue_.push(message);
        condition_.notify_one();
    }

    // Function to start the logger thread
    void startLoggerThread() {
        loggerThread_ = std::thread([this] {
            std::ofstream file(filename_);
            while (true) {
                LogMessage message;
                {
                    std::unique_lock<std::mutex> lock(mutex_);
                    condition_.wait(lock, [this] { return !logQueue_.empty() || stop_; });
                    if (stop_) {
                        return;
                    }
                    message = logQueue_.front();
                    logQueue_.pop();
                }
                file << "Thread " << message.threadId << ": " << message.message << std::endl;
            }
        });
    }

    // Function to stop the logger thread
    void stopLoggerThread() {
        {
            std::unique_lock<std::mutex> lock(mutex_);
            stop_ = true;
        }
        condition_.notify_one();
        loggerThread_.join();
    }

private:
    std::string filename_;
    std::queue<LogMessage> logQueue_;
    std::mutex mutex_;
    std::condition_variable condition_;
    std::thread loggerThread_;
    bool stop_ = false;
};

// Function to write log messages to the shared log file
void writeLogMessages(SharedLogFile& logFile, int threadId) {
    for (int i = 0; i < 10; ++i) {
        LogMessage message;
        message.message = "Log message " + std::to_string(i);
        message.threadId = threadId;
        logFile.writeLogMessage(message);
    }
}

int main() {
    SharedLogFile logFile("log.txt");
    logFile.startLoggerThread();

    // Create multiple threads to write log messages
    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back(writeLogMessages, std::ref(logFile), i);
    }

    // Wait for all threads to finish
    for (auto& thread : threads) {
        thread.join();
    }

    logFile.stopLoggerThread();

    return 0;
}