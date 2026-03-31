#include <iostream>
#include <thread>
#include <chrono>
#include <future>
#include <vector>

// Function to simulate a task
void task(int id, int duration) {
    std::cout << "Task " << id << " started" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(duration));
    std::cout << "Task " << id << " completed" << std::endl;
}

// Function to schedule tasks and report completion times
void scheduleTasks(const std::vector<std::pair<int, int>>& tasks) {
    std::vector<std::future<void>> futures;

    // Start tasks concurrently
    for (const auto& taskInfo : tasks) {
        int id = taskInfo.first;
        int duration = taskInfo.second;
        futures.push_back(std::async(std::launch::async, task, id, duration));
    }

    // Wait for tasks to complete and report completion times
    for (size_t i = 0; i < futures.size(); ++i) {
        futures[i].wait();
        std::cout << "Task " << tasks[i].first << " completed in " << tasks[i].second << " seconds" << std::endl;
    }
}

int main() {
    // Define tasks with their durations
    std::vector<std::pair<int, int>> tasks = {
        {1, 3},  // Task 1 takes 3 seconds
        {2, 2},  // Task 2 takes 2 seconds
        {3, 4},  // Task 3 takes 4 seconds
        {4, 1},  // Task 4 takes 1 second
        {5, 5}   // Task 5 takes 5 seconds
    };

    // Schedule tasks and report completion times
    scheduleTasks(tasks);

    return 0;
}