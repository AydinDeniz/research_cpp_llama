#include <iostream>
#include <fstream>
#include <string>

// Function to print the contents of a file to the console
void printFile(const std::string& filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::cout << line << std::endl;
        }
        file.close();
    } else {
        std::cerr << "Unable to open file " << filename << std::endl;
    }
}

int main() {
    std::string filename;

    // Ask the user for a filename
    std::cout << "Enter a filename: ";
    std::cin >> filename;

    // Print the contents of the file
    printFile(filename);

    return 0;
}