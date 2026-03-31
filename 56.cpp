#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>

// Enum to represent job priority
enum class Priority {
    LOW,
    MEDIUM,
    HIGH
};

// Struct to represent a job
struct Job {
    std::function<void()> task;
    Priority priority;
};

// Comparison function to prioritize jobs
bool operator<(const Job& a, const Job& b) {
    return a.priority < b.priority;
}

// Class to represent a thread pool
class ThreadPool {
public:
    // Constructor to initialize the thread pool
    ThreadPool(size_t minThreads, size_t maxThreads) : minThreads_(minThreads), maxThreads_(maxThreads) {
        // Initialize threads
        for (size_t i = 0; i < minThreads_; ++i) {
            threads_.emplace_back([this] {
                while (true) {
                    Job job;
                    {
                        std::unique_lock<std::mutex> lock(queueMutex_);
                        // Wait for a job to be available
                        condition_.wait(lock, [this] { return !jobQueue_.empty() || stop_; });
                        if (stop_) {
                            return;
                        }
                        job = jobQueue_.top();
                        jobQueue_.pop();
                    }
                    // Execute the job
                    job.task();
                }
            });
        }
    }

    // Destructor to stop the thread pool
    ~ThreadPool() {
        {
            std::unique_lock<std::mutex> lock(queueMutex_);
            stop_ = true;
        }
        condition_.notify_all();
        for (auto& thread : threads_) {
            thread.join();
        }
    }

    // Function to submit a job to the thread pool
    void submitJob(Job job) {
        {
            std::unique_lock<std::mutex> lock(queueMutex_);
            jobQueue_.push(job);
        }
        condition_.notify_one();
        // Dynamically scale threads
        if (jobQueue_.size() > threads_.size() && threads_.size() < maxThreads_) {
            threads_.emplace_back([this] {
                while (true) {
                    Job job;
                    {
                        std::unique_lock<std::mutex> lock(queueMutex_);
                        // Wait for a job to be available
                        condition_.wait(lock, [this] { return !jobQueue_.empty() || stop_; });
                        if (stop_) {
                            return;
                        }
                        job = jobQueue_.top();
                        jobQueue_.pop();
                    }
                    // Execute the job
                    job.task();
                }
            });
        }
    }

private:
    size_t minThreads_;
    size_t maxThreads_;
    std::vector<std::thread> threads_;
    std::priority_queue<Job> jobQueue_;
    std::mutex queueMutex_;
    std::condition_variable condition_;
    bool stop_ = false;
};

int main() {
    ThreadPool threadPool(5, 10);

    // Submit jobs to the thread pool
    for (int i = 0; i < 20; ++i) {
        Job job;
        job.task = [i] { std::cout << "Executing job " << i << std::endl; };
        job.priority = (i % 3 == 0) ? Priority::HIGH : (i % 3 == 1) ? Priority::MEDIUM : Priority::LOW;
        threadPool.submitJob(job);
    }

    return 0;
}