#include <iostream>
#include <fstream>
#include <filesystem>
#include <thread>
#include <chrono>

// Function to watch a directory for file creation and deletion events
void watchDirectory(const std::filesystem::path& directory) {
    namespace fs = std::filesystem;

    // Get the initial directory contents
    std::vector<fs::path> initialContents;
    for (const auto& entry : fs::directory_iterator(directory)) {
        initialContents.push_back(entry.path());
    }

    while (true) {
        // Get the current directory contents
        std::vector<fs::path> currentContents;
        for (const auto& entry : fs::directory_iterator(directory)) {
            currentContents.push_back(entry.path());
        }

        // Check for file creation events
        for (const auto& file : currentContents) {
            if (std::find(initialContents.begin(), initialContents.end(), file) == initialContents.end()) {
                std::cout << "File created: " << file.filename().string() << std::endl;
            }
        }

        // Check for file deletion events
        for (const auto& file : initialContents) {
            if (std::find(currentContents.begin(), currentContents.end(), file) == currentContents.end()) {
                std::cout << "File deleted: " << file.filename().string() << std::endl;
            }
        }

        // Update the initial directory contents
        initialContents = currentContents;

        // Sleep for 1 second before checking again
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

int main() {
    std::filesystem::path directory = "."; // Watch the current directory
    watchDirectory(directory);

    return 0;
}