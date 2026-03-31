#include <iostream>
#include <string>
#include <json/json.h> // Requires jsoncpp library
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to parse JSON data and extract specific fields
void parseJsonData(const std::string& jsonData) {
    Json::Value root;
    Json::Reader reader;

    // Parse JSON data
    if (reader.parse(jsonData, root)) {
        // Extract specific fields
        std::string name = root["name"].asString();
        int age = root["age"].asInt();

        std::cout << "Name: " << name << std::endl;
        std::cout << "Age: " << age << std::endl;
    } else {
        std::cerr << "Error parsing JSON data" << std::endl;
    }
}

int main() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddress, clientAddress;
    socklen_t clientAddressLength = sizeof(clientAddress);

    // Create server socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        std::cerr << "Failed to create server socket" << std::endl;
        return 1;
    }

    // Set server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    // Bind server socket to address
    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Failed to bind server socket" << std::endl;
        return 1;
    }

    // Listen for incoming connections
    if (listen(serverSocket, 1) < 0) {
        std::cerr << "Failed to listen for incoming connections" << std::endl;
        return 1;
    }

    std::cout << "Server listening on port 8080" << std::endl;

    // Accept incoming connection
    clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddress, &clientAddressLength);
    if (clientSocket < 0) {
        std::cerr << "Failed to accept incoming connection" << std::endl;
        return 1;
    }

    std::cout << "Connection accepted from client" << std::endl;

    // Receive JSON data from client
    char buffer[1024];
    int bytesReceived = recv(clientSocket, buffer, 1024, 0);
    if (bytesReceived < 0) {
        std::cerr << "Failed to receive data from client" << std::endl;
        return 1;
    }

    // Parse JSON data and extract specific fields
    parseJsonData(std::string(buffer, bytesReceived));

    // Close sockets
    close(clientSocket);
    close(serverSocket);

    return 0;
}