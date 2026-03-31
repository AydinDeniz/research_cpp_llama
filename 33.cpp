#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

int main() {
    int clientSocket, portNumber;
    std::string serverIP, message;
    struct sockaddr_in serverAddress;

    // Ask the user for the server IP and port number
    std::cout << "Enter the server IP: ";
    std::cin >> serverIP;
    std::cout << "Enter the port number: ";
    std::cin >> portNumber;

    // Create a socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket < 0) {
        handleError("Failed to create socket");
    }

    // Set up the server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(portNumber);
    inet_pton(AF_INET, serverIP.c_str(), &serverAddress.sin_addr);

    // Connect to the server
    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        handleError("Failed to connect to server");
    }

    // Ask the user for a message to send
    std::cout << "Enter a message to send: ";
    std::cin.ignore();
    std::getline(std::cin, message);

    // Send the message to the server
    if (send(clientSocket, message.c_str(), message.length(), 0) < 0) {
        handleError("Failed to send message");
    }

    // Close the socket
    close(clientSocket);

    return 0;
}