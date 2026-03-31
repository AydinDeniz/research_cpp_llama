#include <iostream>
#include <string>
#include <map>

// In-memory user database for demonstration purposes
std::map<std::string, std::string> users = {
    {"john", "password123"},
    {"jane", "ilovecpp"}
};

bool validateCredentials(const std::string& username, const std::string& password) {
    auto it = users.find(username);
    return it != users.end() && it->second == password;
}

void printWelcomeMessage(const std::string& username) {
    std::cout << "Welcome, " << username << "!" << std::endl;
}

void login() {
    std::string username, password;

    std::cout << "Enter your username: ";
    std::cin >> username;

    std::cout << "Enter your password: ";
    std::cin >> password;

    if (validateCredentials(username, password)) {
        printWelcomeMessage(username);
    } else {
        std::cout << "Invalid username or password. Please try again." << std::endl;
    }
}

void createUser() {
    std::string username, password;

    std::cout << "Enter a new username: ";
    std::cin >> username;

    std::cout << "Enter a new password: ";
    std::cin >> password;

    users[username] = password;
    std::cout << "User created successfully!" << std::endl;
}

int main() {
    int choice;
    while (true) {
        std::cout << "1. Login" << std::endl;
        std::cout << "2. Create User" << std::endl;
        std::cout << "3. Exit" << std::endl;
        std::cin >> choice;

        switch (choice) {
            case 1:
                login();
                break;
            case 2:
                createUser();
                break;
            case 3:
                return 0;
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
        }
    }

    return 0;
}