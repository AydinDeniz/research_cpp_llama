#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <functional>
#include <map>

// Class to represent a scheduled task
class Task {
public:
    // Constructor to initialize the task
    Task(const std::string& name, const std::function<void()>& func, const std::chrono::system_clock::time_point& time)
        : name_(name), func_(func), time_(time) {}

    // Function to execute the task
    void execute() {
        func_();
    }

    // Function to get the task name
    std::string getName() const {
        return name_;
    }

    // Function to get the task execution time
    std::chrono::system_clock::time_point getTime() const {
        return time_;
    }

private:
    // Task name
    std::string name_;
    // Task function
    std::function<void()> func_;
    // Task execution time
    std::chrono::system_clock::time_point time_;
};

// Class to manage scheduled tasks
class TaskScheduler {
public:
    // Function to schedule a task
    void scheduleTask(const Task& task) {
        // Lock the mutex to ensure thread safety
        std::lock_guard<std::mutex> lock(mutex_);

        // Add the task to the map
        tasks_[task.getName()] = task;
    }

    // Function to start the task scheduler
    void start() {
        // Start the scheduler thread
        schedulerThread_ = std::thread([this] {
            while (true) {
                // Lock the mutex to ensure thread safety
                std::lock_guard<std::mutex> lock(mutex_);

                // Check if there are any tasks to execute
                for (auto it = tasks_.begin(); it != tasks_.end();) {
                    // Check if the task execution time has arrived
                    if (std::chrono::system_clock::now() >= it->second.getTime()) {
                        // Execute the task
                        it->second.execute();

                        // Remove the task from the map
                        it = tasks_.erase(it);
                    } else {
                        // Move to the next task
                        ++it;
                    }
                }

                // Sleep for 1 second before checking tasks again
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
        });
    }

    // Function to stop the task scheduler
    void stop() {
        // Stop the scheduler thread
        schedulerThread_.join();
    }

private:
    // Map to store scheduled tasks
    std::map<std::string, Task> tasks_;
    // Mutex to ensure thread safety
    std::mutex mutex_;
    // Scheduler thread
    std::thread schedulerThread_;
};

// Example function to schedule
void exampleFunction() {
    std::cout << "Example function executed!" << std::endl;
}

int main() {
    // Create a task scheduler
    TaskScheduler scheduler;

    // Create a task to schedule
    Task task("example_task", exampleFunction, std::chrono::system_clock::now() + std::chrono::seconds(5));

    // Schedule the task
    scheduler.scheduleTask(task);

    // Start the task scheduler
    scheduler.start();

    // Wait for 10 seconds before stopping the scheduler
    std::this_thread::sleep_for(std::chrono::seconds(10));

    // Stop the task scheduler
    scheduler.stop();

    return 0;
}