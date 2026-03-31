#include <iostream>
#include <string>
#include <cstdio>

// Function to execute a shell command
void executeShellCommand(const std::string& command) {
    // Execute the shell command
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        std::cerr << "Error executing shell command" << std::endl;
        return;
    }

    // Read the output
    char buffer[128];
    while (fgets(buffer, 128, pipe)) {
        std::cout << buffer;
    }

    // Close the pipe
    pclose(pipe);
}

int main(int argc, char* argv[]) {
    // Check if a command-line argument is provided
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <command>" << std::endl;
        return 1;
    }

    // Execute the shell command
    executeShellCommand(argv[1]);

    return 0;
}