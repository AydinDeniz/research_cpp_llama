#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <thread>

// Constants for server and client
const int PORT = 8080;
const std::string SERVER_IP = "127.0.0.1";

// Function to handle server operations
void startServer() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddress, clientAddress;
    socklen_t clientAddressLength = sizeof(clientAddress);

    // Create server socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        std::cerr << "Error creating server socket." << std::endl;
        return;
    }

    // Set server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP.c_str(), &serverAddress.sin_addr);

    // Bind server socket to address
    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Error binding server socket." << std::endl;
        return;
    }

    // Listen for incoming connections
    if (listen(serverSocket, 1) < 0) {
        std::cerr << "Error listening for incoming connections." << std::endl;
        return;
    }

    std::cout << "Server started. Waiting for incoming connections..." << std::endl;

    // Accept incoming connection
    clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddress, &clientAddressLength);
    if (clientSocket < 0) {
        std::cerr << "Error accepting incoming connection." << std::endl;
        return;
    }

    std::cout << "Incoming connection accepted." << std::endl;

    // Receive and send messages
    char buffer[256];
    while (true) {
        // Receive message from client
        int bytesReceived = recv(clientSocket, buffer, 256, 0);
        if (bytesReceived < 0) {
            std::cerr << "Error receiving message from client." << std::endl;
            break;
        }

        std::cout << "Client: " << buffer << std::endl;

        // Send response back to client
        std::string response;
        std::cout << "Server: ";
        std::getline(std::cin, response);

        send(clientSocket, response.c_str(), response.length(), 0);
    }

    // Close sockets
    close(clientSocket);
    close(serverSocket);
}

// Function to handle client operations
void startClient() {
    int clientSocket;
    struct sockaddr_in serverAddress;

    // Create client socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket < 0) {
        std::cerr << "Error creating client socket." << std::endl;
        return;
    }

    // Set server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP.c_str(), &serverAddress.sin_addr);

    // Connect to server
    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Error connecting to server." << std::endl;
        return;
    }

    std::cout << "Connected to server." << std::endl;

    // Send and receive messages
    char buffer[256];
    while (true) {
        // Send message to server
        std::string message;
        std::cout << "Client: ";
        std::getline(std::cin, message);

        send(clientSocket, message.c_str(), message.length(), 0);

        // Receive response from server
        int bytesReceived = recv(clientSocket, buffer, 256, 0);
        if (bytesReceived < 0) {
            std::cerr << "Error receiving response from server." << std::endl;
            break;
        }

        std::cout << "Server: " << buffer << std::endl;
    }

    // Close socket
    close(clientSocket);
}

int main() {
    std::cout << "Peer-to-Peer Chat System" << std::endl;
    std::cout << "1. Start Server" << std::endl;
    std::cout << "2. Start Client" << std::endl;

    int choice;
    std::cin >> choice;
    std::cin.ignore(); // Ignore newline character

    if (choice == 1) {
        startServer();
    } else if (choice == 2) {
        startClient();
    } else {
        std::cerr << "Invalid choice." << std::endl;
    }

    return 0;
}