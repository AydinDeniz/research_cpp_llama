#include <iostream>
#include <unistd.h>
#include <sys/times.h>
#include <sys/sysinfo.h>
#include <vector>
#include <algorithm>

// Structure to represent a process
struct Process {
    pid_t pid;
    double cpuUsage;
    double memoryUsage;
};

// Function to get CPU usage of a process
double getCPUUsage(pid_t pid) {
    FILE* file = fopen("/proc/stat", "r");
    if (!file) {
        return 0.0;
    }

    char line[256];
    fgets(line, 256, file);
    fclose(file);

    std::istringstream iss(line);
    std::string token;
    iss >> token; // Skip "cpu"

    double userTime, systemTime;
    iss >> userTime >> systemTime;

    return (userTime + systemTime) / sysconf(_SC_CLK_TCK);
}

// Function to get memory usage of a process
double getMemoryUsage(pid_t pid) {
    FILE* file = fopen(("/proc/" + std::to_string(pid) + "/status").c_str(), "r");
    if (!file) {
        return 0.0;
    }

    char line[256];
    while (fgets(line, 256, file)) {
        std::istringstream iss(line);
        std::string token;
        iss >> token;

        if (token == "VmRSS:") {
            double memoryUsage;
            iss >> memoryUsage;
            fclose(file);
            return memoryUsage / 1024.0; // Convert to MB
        }
    }

    fclose(file);
    return 0.0;
}

// Function to get all running processes
std::vector<Process> getProcesses() {
    std::vector<Process> processes;
    for (pid_t pid = 0; pid <= sysconf(_SC_PID_MAX); ++pid) {
        if (kill(pid, 0) == 0) {
            Process process;
            process.pid = pid;
            process.cpuUsage = getCPUUsage(pid);
            process.memoryUsage = getMemoryUsage(pid);
            processes.push_back(process);
        }
    }
    return processes;
}

// Function to print top 5 CPU consumers
void printTopCPUConsumers(const std::vector<Process>& processes) {
    std::cout << "Top 5 CPU consumers:" << std::endl;
    std::vector<Process> sortedProcesses = processes;
    std::sort(sortedProcesses.begin(), sortedProcesses.end(), [](const Process& a, const Process& b) {
        return a.cpuUsage > b.cpuUsage;
    });

    for (size_t i = 0; i < 5 && i < sortedProcesses.size(); ++i) {
        std::cout << (i + 1) << ". PID " << sortedProcesses[i].pid << ": " << sortedProcesses[i].cpuUsage << "%" << std::endl;
    }
}

// Function to print top 5 memory consumers
void printTopMemoryConsumers(const std::vector<Process>& processes) {
    std::cout << "Top 5 memory consumers:" << std::endl;
    std::vector<Process> sortedProcesses = processes;
    std::sort(sortedProcesses.begin(), sortedProcesses.end(), [](const Process& a, const Process& b) {
        return a.memoryUsage > b.memoryUsage;
    });

    for (size_t i = 0; i < 5 && i < sortedProcesses.size(); ++i) {
        std::cout << (i + 1) << ". PID " << sortedProcesses[i].pid << ": " << sortedProcesses[i].memoryUsage << " MB" << std::endl;
    }
}

int main() {
    while (true) {
        std::vector<Process> processes = getProcesses();
        printTopCPUConsumers(processes);
        printTopMemoryConsumers(processes);
        sleep(10);
    }

    return 0;
}