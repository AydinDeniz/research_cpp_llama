#include <iostream>
#include <string>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void executeCommand(const std::string& command) {
    pid_t pid = fork();
    if (pid == -1) {
        std::cerr << "Error: Unable to fork process" << std::endl;
        return;
    }

    if (pid == 0) {
        // Child process
        execl("/bin/sh", "sh", "-c", command.c_str(), (char*)NULL);
        std::cerr << "Error: Unable to execute command" << std::endl;
        exit(1);
    }

    // Parent process
    wait(NULL);
}

int main() {
    std::string command;
    while (true) {
        std::cout << ">>> ";
        std::getline(std::cin, command);
        if (command == "exit") {
            break;
        }
        executeCommand(command);
    }
    return 0;
}