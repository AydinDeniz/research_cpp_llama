#include <iostream>
#include <string>
#include <fstream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Function to send a file over TCP
void sendFile(int socket, const std::string& filePath) {
    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        handleError("Failed to open file");
    }

    // Get the file size
    file.seekg(0, std::ios::end);
    int fileSize = file.tellg();
    file.seekg(0, std::ios::beg);

    // Send the file size to the client
    send(socket, &fileSize, sizeof(fileSize), 0);

    // Send the file to the client
    char buffer[1024];
    while (true) {
        file.read(buffer, 1024);
        int bytesRead = file.gcount();
        if (bytesRead <= 0) {
            break;
        }
        send(socket, buffer, bytesRead, 0);
    }

    file.close();
}

// Function to receive a file over TCP
void receiveFile(int socket, const std::string& filePath) {
    std::ofstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        handleError("Failed to open file");
    }

    // Receive the file size from the server
    int fileSize;
    recv(socket, &fileSize, sizeof(fileSize), 0);

    // Receive the file from the server
    char buffer[1024];
    while (fileSize > 0) {
        int bytesReceived = recv(socket, buffer, 1024, 0);
        if (bytesReceived <= 0) {
            break;
        }
        file.write(buffer, bytesReceived);
        fileSize -= bytesReceived;
    }

    file.close();
}

int main() {
    int serverSocket, portNumber = 8080;
    struct sockaddr_in serverAddress;

    // Create a socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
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

    // Listen for incoming connections
    if (listen(serverSocket, 5) < 0) {
        handleError("Failed to listen for connections");
    }

    std::cout << "File transfer server listening on port " << portNumber << std::endl;

    while (true) {
        struct sockaddr_in clientAddress;
        socklen_t clientAddressLength = sizeof(clientAddress);
        int clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddress, &clientAddressLength);
        if (clientSocket < 0) {
            handleError("Failed to accept client connection");
        }

        std::string command;
        recv(clientSocket, &command, sizeof(command), 0);

        if (command == "upload") {
            std::string filePath;
            recv(clientSocket, &filePath, sizeof(filePath), 0);
            receiveFile(clientSocket, filePath);
        } else if (command == "download") {
            std::string filePath;
            recv(clientSocket, &filePath, sizeof(filePath), 0);
            sendFile(clientSocket, filePath);
        }

        close(clientSocket);
    }

    close(serverSocket);

    return 0;
}
#include <iostream>
#include <string>
#include <fstream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int clientSocket, portNumber = 8080;
    struct sockaddr_in serverAddress;
    std::string command, filePath;

    // Create a socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket < 0) {
        std::cerr << "Error creating socket" << std::endl;
        return 1;
    }

    // Set up the server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(portNumber);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    // Connect to the server
    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Error connecting to server" << std::endl;
        return 1;
    }

    std::cout << "Enter command (upload/download): ";
    std::cin >> command;

    if (command == "upload") {
        std::cout << "Enter file path: ";
        std::cin >> filePath;
        send(clientSocket, &command, sizeof(command), 0);
        send(clientSocket, &filePath, sizeof(filePath), 0);
        sendFile(clientSocket, filePath);
    } else if (command == "download") {
        std::cout << "Enter file path: ";
        std::cin >> filePath;
        send(clientSocket, &command, sizeof(command), 0);
        send(clientSocket, &filePath, sizeof(filePath), 0);
        receiveFile(clientSocket, filePath);
    }

    close(clientSocket);

    return 0;
}