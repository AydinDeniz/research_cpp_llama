#include <iostream>
#include <stdexcept>
#include <string>
#include <cstdlib>

// Function to execute a command using the system shell
void executeCommand(const std::string& command) {
    // Execute the command using the system function
    int result = std::system(command.c_str());

    // Check the return value of the system function
    if (result != 0) {
        throw std::runtime_error("Command execution failed");
    }
}

int main() {
    std::string command;

    // Ask the user for a command
    std::cout << "Enter a command: ";
    std::getline(std::cin, command);

    try {
        // Execute the command
        executeCommand(command);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}