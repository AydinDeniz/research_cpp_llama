#include <iostream>
#include <fstream>
#include <string>

// Function to log user-entered text to a file
void logTextToFile(const std::string& filename, const std::string& text) {
    std::ofstream file(filename, std::ios_base::app);
    if (file.is_open()) {
        file << text << std::endl;
        file.close();
        std::cout << "Text logged to file successfully." << std::endl;
    } else {
        std::cerr << "Error opening file for logging." << std::endl;
    }
}

int main() {
    std::string filename = "app.log";
    std::string text;

    while (true) {
        std::cout << "Enter text to log (or 'quit' to exit):" << std::endl;
        std::getline(std::cin, text);

        if (text == "quit") {
            break;
        }

        logTextToFile(filename, text);
    }

    return 0;
}