#include <iostream>
#include <string>

// Function to get user input and store it in a dynamically allocated string buffer
void getUserInput() {
    std::string input;
    std::cout << "Enter your input: ";
    std::getline(std::cin, input);

    // Dynamically allocate a string buffer
    char* buffer = new char[input.length() + 1];

    // Copy the user input into the buffer
    for (size_t i = 0; i < input.length(); i++) {
        buffer[i] = input[i];
    }
    buffer[input.length()] = '\0'; // Null-terminate the buffer

    // Print the user input from the buffer
    std::cout << "You entered: " << buffer << std::endl;

    // Deallocate the buffer
    delete[] buffer;
}

int main() {
    getUserInput();
    return 0;
}