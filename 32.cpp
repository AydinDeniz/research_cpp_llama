#include <iostream>
#include <string>

// Function to reverse a string using a character buffer
void reverseString(const std::string& str) {
    int length = str.length();
    char* buffer = new char[length + 1];

    // Copy the string into the buffer
    for (int i = 0; i < length; i++) {
        buffer[i] = str[i];
    }
    buffer[length] = '\0'; // Null-terminate the buffer

    // Reverse the buffer
    int left = 0;
    int right = length - 1;
    while (left < right) {
        char temp = buffer[left];
        buffer[left] = buffer[right];
        buffer[right] = temp;
        left++;
        right--;
    }

    // Print the reversed buffer
    std::cout << "Reversed string: " << buffer << std::endl;

    delete[] buffer; // Deallocate the buffer
}

int main() {
    std::string input;

    // Ask the user for a string
    std::cout << "Enter a string: ";
    std::getline(std::cin, input);

    // Reverse and print the string
    reverseString(input);

    return 0;
}