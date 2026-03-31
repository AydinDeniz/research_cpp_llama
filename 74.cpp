#include <iostream>
#include <fstream>
#include <string>
#include <future>
#include <thread>

// Class to perform asynchronous file I/O operations
class AsyncFileIO {
public:
    // Constructor to open file
    AsyncFileIO(const std::string& filename) : filename_(filename) {}

    // Function to read file asynchronously
    std::future<std::string> readAsync() {
        return std::async(std::launch::async, [this] {
            std::ifstream file(filename_);
            if (!file.is_open()) {
                std::cerr << "Error opening file for reading." << std::endl;
                return std::string();
            }

            std::string contents((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
            file.close();
            return contents;
        });
    }

    // Function to write to file asynchronously
    std::future<void> writeAsync(const std::string& contents) {
        return std::async(std::launch::async, [this, contents] {
            std::ofstream file(filename_);
            if (!file.is_open()) {
                std::cerr << "Error opening file for writing." << std::endl;
                return;
            }

            file << contents;
            file.close();
        });
    }

private:
    std::string filename_;
};

int main() {
    AsyncFileIO fileIO("example.txt");

    // Read file asynchronously
    std::future<std::string> readFuture = fileIO.readAsync();
    std::cout << "Reading file..." << std::endl;
    std::string contents = readFuture.get();
    std::cout << "File contents: " << contents << std::endl;

    // Write to file asynchronously
    std::string newContents = "Hello, World!";
    std::future<void> writeFuture = fileIO.writeAsync(newContents);
    std::cout << "Writing to file..." << std::endl;
    writeFuture.get();
    std::cout << "Write operation completed." << std::endl;

    return 0;
}