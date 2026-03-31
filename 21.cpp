#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

// Function to perform work in a child process
void childWork(int pipeFD) {
    // Close the read end of the pipe
    close(pipeFD);

    // Simulate some work
    std::cout << "Child process working..." << std::endl;
    sleep(2);

    // Send a message to the parent process
    const char* message = "Work done!";
    write(pipeFD + 1, message, strlen(message) + 1);

    // Close the write end of the pipe
    close(pipeFD + 1);

    // Exit the child process
    exit(0);
}

int main() {
    int numChildren = 3;
    int pipes[numChildren][2];

    // Create pipes for inter-process communication
    for (int i = 0; i < numChildren; ++i) {
        if (pipe(pipes[i]) == -1) {
            std::cerr << "Error creating pipe" << std::endl;
            return 1;
        }
    }

    // Spawn child processes
    for (int i = 0; i < numChildren; ++i) {
        pid_t pid = fork();

        if (pid == -1) {
            std::cerr << "Error spawning child process" << std::endl;
            return 1;
        } else if (pid == 0) {
            // Child process
            childWork(pipes[i][0]);
        }
    }

    // Parent process
    std::cout << "Parent process waiting for children to finish..." << std::endl;

    // Read messages from child processes
    for (int i = 0; i < numChildren; ++i) {
        char buffer[256];
        read(pipes[i][0], buffer, 256);
        std::cout << "Received message from child " << i + 1 << ": " << buffer << std::endl;

        // Close the read end of the pipe
        close(pipes[i][0]);
    }

    // Wait for child processes to finish
    for (int i = 0; i < numChildren; ++i) {
        wait(NULL);
    }

    std::cout << "Parent process finished" << std::endl;

    return 0;
}