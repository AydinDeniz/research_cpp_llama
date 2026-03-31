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
    int serverSocket, portNumber = 8080;
    struct sockaddr_in serverAddress, clientAddress;
    socklen_t clientAddressLength = sizeof(clientAddress);
    char buffer[1024];

    // Create a UDP socket
    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (serverSocket < 0) {
        handleError("Failed to create socket");
    }

    // Set up the server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(portNumber);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    // Bind the socket to the server address
    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        handleError("Failed to bind socket");
    }

    std::cout << "UDP server listening on port " << portNumber << std::endl;

    while (true) {
        // Receive a datagram from a client
        int bytesReceived = recvfrom(serverSocket, buffer, 1024, 0, (struct sockaddr*)&clientAddress, &clientAddressLength);
        if (bytesReceived < 0) {
            handleError("Failed to receive datagram");
        }

        // Print the sender address and message
        std::cout << "Received from " << inet_ntoa(clientAddress.sin_addr) << ":" << ntohs(clientAddress.sin_port) << std::endl;
        std::cout << "Message: " << buffer << std::endl;
    }

    // Close the socket
    close(serverSocket);

    return 0;
}
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int clientSocket, portNumber = 8080;
    struct sockaddr_in serverAddress;
    std::string message = "Hello, server!";

    // Create a UDP socket
    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (clientSocket < 0) {
        std::cerr << "Error creating socket" << std::endl;
        return 1;
    }

    // Set up the server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(portNumber);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    // Send a datagram to the server
    sendto(clientSocket, message.c_str(), message.length(), 0, (struct sockaddr*)&serverAddress, sizeof(serverAddress));

    // Close the socket
    close(clientSocket);

    return 0;
}