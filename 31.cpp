#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

// Function to register a new user
void registerUser(const std::string& username, const std::string& password) {
    std::ofstream file("users.txt", std::ios::app);
    if (file.is_open()) {
        file << username << ":" << password << std::endl;
        file.close();
        std::cout << "User registered successfully." << std::endl;
    } else {
        std::cerr << "Unable to open file." << std::endl;
    }
}

// Function to check user credentials
bool checkCredentials(const std::string& username, const std::string& password) {
    std::ifstream file("users.txt");
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            size_t colonPos = line.find(":");
            if (colonPos != std::string::npos) {
                std::string storedUsername = line.substr(0, colonPos);
                std::string storedPassword = line.substr(colonPos + 1);
                if (storedUsername == username && storedPassword == password) {
                    return true;
                }
            }
        }
        file.close();
    } else {
        std::cerr << "Unable to open file." << std::endl;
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
                break;
            case 2:
                std::cout << "Enter username: ";
                std::cin >> username;
                std::cout << "Enter password: ";
                std::cin >> password;
                if (checkCredentials(username, password)) {
                    std::cout << "Login successful." << std::endl;
                } else {
                    std::cout << "Invalid username or password." << std::endl;
                }
                break;
            case 3:
                return 0;
            default:
                std::cout << "Invalid choice." << std::endl;
        }
    }

    return 0;
}