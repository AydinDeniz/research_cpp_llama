#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdio>
#include <memory>
#include <array>
#include <unistd.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <signal.h>
#include <fcntl.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Function to compile C++ code
void compileCode(const std::string& code, const std::string& output) {
    std::string command = "g++ -o " + output + " -";
    FILE* pipe = popen(command.c_str(), "w");
    if (pipe == nullptr) {
        handleError("Failed to open pipe");
    }

    fwrite(code.c_str(), 1, code.length(), pipe);
    pclose(pipe);
}

// Function to run compiled code
void runCode(const std::string& output, int timeout, int memoryLimit) {
    pid_t pid = fork();
    if (pid == -1) {
        handleError("Failed to fork process");
    } else if (pid == 0) {
        // Child process

        // Set timeout
        alarm(timeout);

        // Set memory limit
        struct rlimit limit;
        limit.rlim_cur = memoryLimit * 1024 * 1024;
        limit.rlim_max = limit.rlim_cur;
        if (setrlimit(RLIMIT_AS, &limit) != 0) {
            handleError("Failed to set memory limit");
        }

        // Run code
        execl(output.c_str(), output.c_str(), nullptr);
        handleError("Failed to execute code");
    } else {
        // Parent process

        // Wait for child process to finish
        int status;
        waitpid(pid, &status, 0);

        // Check if child process timed out
        if (WIFEXITED(status) && WEXITSTATUS(status) == 124) {
            std::cout << "Timeout" << std::endl;
        }

        // Check if child process exceeded memory limit
        if (WIFSIGNALED(status) && WTERMSIG(status) == SIGSEGV) {
            std::cout << "Memory limit exceeded" << std::endl;
        }
    }
}

int main() {
    std::string code = R"(
        #include <iostream>

        int main() {
            std::cout << "Hello, World!" << std::endl;
            return 0;
        }
    )";

    std::string output = "output";
    int timeout = 10; // seconds
    int memoryLimit = 100; // MB

    compileCode(code, output);
    runCode(output, timeout, memoryLimit);

    return 0;
}