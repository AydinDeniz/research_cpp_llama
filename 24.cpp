#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdio>
#include <memory>

// Function to execute a shell command and capture its output
std::string executeShellCommand(const std::string& command) {
    // Create a pipe to capture the output of the shell command
    std::shared_ptr<FILE> pipe(popen(command.c_str(), "r"), pclose);
    if (!pipe) {
        throw std::runtime_error("Error creating pipe");
    }

    // Read the output of the shell command into a string
    std::string output;
    char buffer[1024];
    while (fgets(buffer, 1024, pipe.get())) {
        output += buffer;
    }

    // Return the output of the shell command
    return output;
}

// Function to execute a shell command and capture its output, with error handling
std::string executeShellCommandWithErrorHandling(const std::string& command) {
    try {
        // Execute the shell command and capture its output
        std::string output = executeShellCommand(command);

        // Return the output of the shell command
        return output;
    } catch (const std::exception& e) {
        // Handle any exceptions that occur during execution
        std::cerr << "Error executing shell command: " << e.what() << std::endl;
        return "";
    }
}

// Function to execute a shell command and capture its output, with timeout
std::string executeShellCommandWithTimeout(const std::string& command, int timeout) {
    // Create a pipe to capture the output of the shell command
    std::shared_ptr<FILE> pipe(popen(command.c_str(), "r"), pclose);
    if (!pipe) {
        throw std::runtime_error("Error creating pipe");
    }

    // Set up a timeout for the shell command
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(fileno(pipe.get()), &fds);
    struct timeval tv;
    tv.tv_sec = timeout;
    tv.tv_usec = 0;

    // Wait for the shell command to complete or the timeout to expire
    int result = select(fileno(pipe.get()) + 1, &fds, NULL, NULL, &tv);
    if (result == -1) {
        throw std::runtime_error("Error waiting for shell command to complete");
    } else if (result == 0) {
        // Timeout expired, kill the shell command
        pclose(pipe.get());
        throw std::runtime_error("Timeout expired");
    }

    // Read the output of the shell command into a string
    std::string output;
    char buffer[1024];
    while (fgets(buffer, 1024, pipe.get())) {
        output += buffer;
    }

    // Return the output of the shell command
    return output;
}

int main() {
    try {
        // Execute a shell command and capture its output
        std::string command = "ping -c 4 google.com";
        std::string output = executeShellCommand(command);

        // Print the output of the shell command
        std::cout << output << std::endl;

        // Execute a shell command and capture its output, with error handling
        command = "traceroute google.com";
        output = executeShellCommandWithErrorHandling(command);

        // Print the output of the shell command
        std::cout << output << std::endl;

        // Execute a shell command and capture its output, with timeout
        command = "sleep 10";
        int timeout = 5;
        output = executeShellCommandWithTimeout(command, timeout);

        // Print the output of the shell command
        std::cout << output << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}