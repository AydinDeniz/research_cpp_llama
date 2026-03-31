#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Function to trim whitespace from a string
std::string trimWhitespace(const std::string& input) {
    std::size_t start = input.find_first_not_of(" \t\r\n");
    std::size_t end = input.find_last_not_of(" \t\r\n");
    return input.substr(start, end - start + 1);
}

// Function to remove non-alphanumeric characters from a string
std::string removeNonAlphanumeric(const std::string& input) {
    std::string result;
    for (char c : input) {
        if (std::isalnum(c)) {
            result += c;
        }
    }
    return result;
}

// Function to save a string to a file
void saveToFile(const std::string& input, const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        handleError("Failed to open file");
    }
    file << input << std::endl;
    file.close();
}

int main() {
    std::string input;
    std::cout << "Enter your input: ";
    std::getline(std::cin, input);

    // Trim whitespace
    input = trimWhitespace(input);

    // Remove non-alphanumeric characters
    input = removeNonAlphanumeric(input);

    // Save to file
    std::string filename = "output.txt";
    saveToFile(input, filename);

    std::cout << "Input saved to " << filename << std::endl;

    return 0;
}