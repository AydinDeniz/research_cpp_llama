#include <iostream>
#include <fstream>
#include <string>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Function to log a message to a file
void logMessage(const std::string& message, const std::string& logFile) {
    std::ofstream file(logFile, std::ios_base::app);
    if (!file.is_open()) {
        handleError("Failed to open log file");
    }
    file << message << std::endl;
    file.close();
}

// Function to start a service
pid_t startService(const std::string& command) {
    pid_t pid = fork();
    if (pid == -1) {
        handleError("Failed to fork process");
    } else if (pid == 0) {
        // Child process
        execl("/bin/sh", "sh", "-c", command.c_str(), nullptr);
        handleError("Failed to execute command");
    }
    return pid;
}

// Function to monitor a service and restart it if it crashes
void monitorService(pid_t pid, const std::string& command, const std::string& logFile) {
    int status;
    while (true) {
        waitpid(pid, &status, 0);
        if (WIFEXITED(status)) {
            // Process exited normally
            logMessage("Service exited normally", logFile);
        } else if (WIFSIGNALED(status)) {
            // Process was terminated by a signal
            logMessage("Service crashed with signal " + std::to_string(WTERMSIG(status)), logFile);
        }

        // Restart the service
        pid = startService(command);
        logMessage("Service restarted with pid " + std::to_string(pid), logFile);
    }
}

int main() {
    std::string command = "./my_service";
    std::string logFile = "service.log";

    pid_t pid = startService(command);
    logMessage("Service started with pid " + std::to_string(pid), logFile);

    monitorService(pid, command, logFile);

    return 0;
}