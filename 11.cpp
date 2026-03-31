#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

// TCP Server
void startServer() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddress, clientAddress;
    socklen_t clientAddressLength = sizeof(clientAddress);

    // Create server socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        std::cerr << "Failed to create server socket" << std::endl;
        return;
    }

    // Set server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    // Bind server socket to address
    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Failed to bind server socket" << std::endl;
        return;
    }

    // Listen for incoming connections
    if (listen(serverSocket, 1) < 0) {
        std::cerr << "Failed to listen for incoming connections" << std::endl;
        return;
    }

    std::cout << "Server listening on port " << PORT << std::endl;

    // Accept incoming connection
    clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddress, &clientAddressLength);
    if (clientSocket < 0) {
        std::cerr << "Failed to accept incoming connection" << std::endl;
        return;
    }

    std::cout << "Connection accepted from client" << std::endl;

    // Exchange messages with client
    std::string message;
    while (true) {
        // Receive message from client
        char buffer[256];
        int bytesReceived = recv(clientSocket, buffer, 256, 0);
        if (bytesReceived < 0) {
            std::cerr << "Failed to receive message from client" << std::endl;
            break;
        }
        buffer[bytesReceived] = '\0';
        std::cout << "Client: " << buffer << std::endl;

        // Send response to client
        std::cout << "Server: ";
        std::getline(std::cin, message);
        send(clientSocket, message.c_str(), message.length(), 0);
    }

    // Close sockets
    close(clientSocket);
    close(serverSocket);
}

// TCP Client
void startClient() {
    int clientSocket;
    struct sockaddr_in serverAddress;

    // Create client socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket < 0) {
        std::cerr << "Failed to create client socket" << std::endl;
        return;
    }

    // Set server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    // Connect to server
    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Failed to connect to server" << std::endl;
        return;
    }

    std::cout << "Connected to server" << std::endl;

    // Exchange messages with server
    std::string message;
    while (true) {
        // Send message to server
        std::cout << "Client: ";
        std::getline(std::cin, message);
        send(clientSocket, message.c_str(), message.length(), 0);

        // Receive response from server
        char buffer[256];
        int bytesReceived = recv(clientSocket, buffer, 256, 0);
        if (bytesReceived < 0) {
            std::cerr << "Failed to receive message from server" << std::endl;
            break;
        }
        buffer[bytesReceived] = '\0';
        std::cout << "Server: " << buffer << std::endl;
    }

    // Close socket
    close(clientSocket);
}

int main() {
    std::cout << "1. Start Server" << std::endl;
    std::cout << "2. Start Client" << std::endl;
    int choice;
    std::cin >> choice;
    std::cin.ignore();

    if (choice == 1) {
        startServer();
    } else if (choice == 2) {
        startClient();
    }

    return 0;
}