#include <iostream>
#include <fstream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to upload a file to an HTTP server
void uploadFile(const std::string& filePath, const std::string& serverIp, int serverPort) {
    // Create a socket
    int socket = socket(AF_INET, SOCK_STREAM, 0);
    if (socket < 0) {
        std::cerr << "Error creating socket" << std::endl;
        return;
    }

    // Set up the server address
    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(serverPort);
    inet_pton(AF_INET, serverIp.c_str(), &serverAddress.sin_addr);

    // Connect to the server
    if (connect(socket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Error connecting to server" << std::endl;
        close(socket);
        return;
    }

    // Open the file
    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error opening file" << std::endl;
        close(socket);
        return;
    }

    // Get the file size
    file.seekg(0, std::ios::end);
    int fileSize = file.tellg();
    file.seekg(0, std::ios::beg);

    // Send the HTTP request
    std::string request = "POST / HTTP/1.1\r\nHost: " + serverIp + ":" + std::to_string(serverPort) + "\r\nContent-Length: " + std::to_string(fileSize) + "\r\n\r\n";
    send(socket, request.c_str(), request.size(), 0);

    // Send the file
    char buffer[1024];
    while (file.read(buffer, 1024)) {
        send(socket, buffer, file.gcount(), 0);
    }

    // Close the file and socket
    file.close();
    close(socket);
}

int main() {
    // Get the file path, server IP, and server port from the user
    std::string filePath;
    std::cout << "Enter the file path: ";
    std::cin >> filePath;

    std::string serverIp;
    std::cout << "Enter the server IP: ";
    std::cin >> serverIp;

    int serverPort;
    std::cout << "Enter the server port: ";
    std::cin >> serverPort;

    // Upload the file
    uploadFile(filePath, serverIp, serverPort);

    return 0;
}