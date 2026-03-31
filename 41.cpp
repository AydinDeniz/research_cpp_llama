#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Function to register a new user
void registerUser(const std::string& username, const std::string& password) {
    std::ofstream file("credentials.txt", std::ios::app);
    if (!file.is_open()) {
        handleError("Failed to open file");
    }

    file << username << ":" << password << std::endl;
    file.close();
}

// Function to verify user credentials during login
bool verifyCredentials(const std::string& username, const std::string& password) {
    std::ifstream file("credentials.txt");
    if (!file.is_open()) {
        handleError("Failed to open file");
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string storedUsername, storedPassword;
        std::getline(iss, storedUsername, ':');
        std::getline(iss, storedPassword);

        if (storedUsername == username && storedPassword == password) {
            return true;
        }
    }

    return false;
}

int main() {
    int choice;
    std::string username, password;

    while (true) {
        std::cout << "1. Register" << std::endl;
        std::cout << "2. Login" << std::endl;
        std::cout << "3. Exit" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                std::cout << "Enter username: ";
                std::cin >> username;
                std::cout << "Enter password: ";
                std::cin >> password;
                registerUser(username, password);
                std::cout << "Registration successful!" << std::endl;
                break;
            case 2:
                std::cout << "Enter username: ";
                std::cin >> username;
                std::cout << "Enter password: ";
                std::cin >> password;
                if (verifyCredentials(username, password)) {
                    std::cout << "Login successful!" << std::endl;
                } else {
                    std::cout << "Invalid credentials!" << std::endl;
                }
                break;
            case 3:
                return 0;
            default:
                std::cout << "Invalid choice!" << std::endl;
        }
    }

    return 0;
}