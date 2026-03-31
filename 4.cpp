#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

// Function to copy the contents of one file to another
void copyFile(const std::string& sourceFilename, const std::string& destinationFilename) {
    // Open the source file in binary mode
    std::ifstream sourceFile(sourceFilename, std::ios::binary);
    if (!sourceFile.is_open()) {
        throw std::runtime_error("Error opening source file");
    }

    // Open the destination file in binary mode
    std::ofstream destinationFile(destinationFilename, std::ios::binary);
    if (!destinationFile.is_open()) {
        sourceFile.close();
        throw std::runtime_error("Error opening destination file");
    }

    // Get the size of the source file
    sourceFile.seekg(0, std::ios::end);
    std::streamsize fileSize = sourceFile.tellg();
    sourceFile.seekg(0, std::ios::beg);

    // Copy the contents of the source file to the destination file
    char* buffer = new char[1024];
    while (fileSize > 0) {
        // Read a chunk of data from the source file
        std::streamsize bytesRead = sourceFile.read(buffer, 1024).gcount();
        if (bytesRead == 0) {
            break;
        }

        // Write the chunk of data to the destination file
        destinationFile.write(buffer, bytesRead);

        // Update the file size
        fileSize -= bytesRead;
    }

    // Clean up
    delete[] buffer;
    sourceFile.close();
    destinationFile.close();
}

int main() {
    try {
        // Get the source and destination filenames from the user
        std::string sourceFilename;
        std::cout << "Enter the source filename: ";
        std::cin >> sourceFilename;

        std::string destinationFilename;
        std::cout << "Enter the destination filename: ";
        std::cin >> destinationFilename;

        // Copy the contents of the source file to the destination file
        copyFile(sourceFilename, destinationFilename);

        std::cout << "File copied successfully" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}