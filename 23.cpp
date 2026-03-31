#include <iostream>
#include <fstream>
#include <filesystem>
#include <stdexcept>

// Function to get file size in bytes
size_t getFileSize(const std::filesystem::path& filePath) {
    std::ifstream file(filePath, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file");
    }
    return file.tellg();
}

// Function to list files larger than a given size threshold
void listLargeFiles(const std::filesystem::path& directory, size_t sizeThreshold) {
    for (const auto& entry : std::filesystem::recursive_directory_iterator(directory)) {
        if (entry.is_regular_file()) {
            size_t fileSize = getFileSize(entry.path());
            if (fileSize > sizeThreshold) {
                std::cout << entry.path().string() << ": " << fileSize << " bytes" << std::endl;
            }
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <directory> <size_threshold>" << std::endl;
        return 1;
    }

    std::filesystem::path directory(argv[1]);
    size_t sizeThreshold = std::stoul(argv[2]);

    if (!std::filesystem::exists(directory)) {
        std::cerr << "Directory does not exist" << std::endl;
        return 1;
    }

    if (!std::filesystem::is_directory(directory)) {
        std::cerr << "Path is not a directory" << std::endl;
        return 1;
    }

    listLargeFiles(directory, sizeThreshold);

    return 0;
}