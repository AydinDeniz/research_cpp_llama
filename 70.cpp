#include <iostream>
#include <fstream>
#include <string>

// Function to copy a file from one path to another
bool copyFile(const std::string& sourcePath, const std::string& destinationPath) {
    std::ifstream sourceFile(sourcePath, std::ios::binary);
    std::ofstream destinationFile(destinationPath, std::ios::binary);

    if (!sourceFile.is_open()) {
        std::cerr << "Error opening source file." << std::endl;
        return false;
    }

    if (!destinationFile.is_open()) {
        std::cerr << "Error opening destination file." << std::endl;
        return false;
    }

    destinationFile << sourceFile.rdbuf();
    sourceFile.close();
    destinationFile.close();

    return true;
}

int main() {
    std::string sourcePath, destinationPath;

    std::cout << "Enter the source file path: ";
    std::cin >> sourcePath;

    std::cout << "Enter the destination file path: ";
    std::cin >> destinationPath;

    if (copyFile(sourcePath, destinationPath)) {
        std::cout << "File copied successfully." << std::endl;
    } else {
        std::cerr << "Error copying file." << std::endl;
    }

    return 0;
}