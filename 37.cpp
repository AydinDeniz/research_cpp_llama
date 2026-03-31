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

// Function to send a GET request to an HTTP endpoint
std::string sendGetRequest(const std::string& host, const std::string& path, int port = 80) {
    int clientSocket;
    struct sockaddr_in serverAddress;
    std::string request = "GET " + path + " HTTP/1.1\r\nHost: " + host + "\r\n\r\n";
    char buffer[1024];

    // Create a socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket < 0) {
        handleError("Failed to create socket");
    }

    // Set up the server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    // Connect to the server
    if (connect(clientSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        handleError("Failed to connect to server");
    }

    // Send the GET request
    send(clientSocket, request.c_str(), request.length(), 0);

    // Receive the response
    std::string response;
    while (true) {
        int bytesReceived = recv(clientSocket, buffer, 1024, 0);
        if (bytesReceived <= 0) {
            break;
        }
        response += std::string(buffer, bytesReceived);
    }

    // Close the socket
    close(clientSocket);

    return response;
}

int main() {
    std::string host = "localhost";
    std::string path = "/api/data";
    std::string response = sendGetRequest(host, path);

    std::cout << "Response:" << std::endl;
    std::cout << response << std::endl;

    return 0;
}