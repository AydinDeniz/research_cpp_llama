#include <iostream>
#include <string>
#include <json/json.h> // Requires jsoncpp library
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Function to read JSON-formatted configuration data from a network stream
Json::Value readJsonConfig(int socket) {
    std::string jsonData;
    char buffer[1024];

    // Receive JSON data from the network stream
    while (true) {
        int bytesReceived = recv(socket, buffer, 1024, 0);
        if (bytesReceived <= 0) {
            break;
        }
        jsonData += std::string(buffer, bytesReceived);
    }

    // Parse the JSON data
    Json::Value config;
    Json::Reader reader;
    if (!reader.parse(jsonData, config)) {
        handleError("Failed to parse JSON data");
    }

    return config;
}

// Function to validate the fields in the JSON configuration data
bool validateConfig(const Json::Value& config) {
    // Check if the required fields are present
    if (!config.isMember("server") || !config.isMember("port")) {
        return false;
    }

    // Check the data types of the fields
    if (!config["server"].isString() || !config["port"].isInt()) {
        return false;
    }

    return true;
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

    std::cout << "Server listening on port " << portNumber << std::endl;

    while (true) {
        struct sockaddr_in clientAddress;
        socklen_t clientAddressLength = sizeof(clientAddress);
        int clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddress, &clientAddressLength);
        if (clientSocket < 0) {
            handleError("Failed to accept client connection");
        }

        // Read JSON configuration data from the client
        Json::Value config = readJsonConfig(clientSocket);

        // Validate the fields in the JSON configuration data
        if (validateConfig(config)) {
            std::cout << "Valid configuration received from client" << std::endl;
        } else {
            std::cout << "Invalid configuration received from client" << std::endl;
        }

        close(clientSocket);
    }

    close(serverSocket);

    return 0;
}
#include <iostream>
#include <string>
#include <json/json.h> // Requires jsoncpp library
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int clientSocket, portNumber = 8080;
    struct sockaddr_in serverAddress;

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

    // Create a JSON configuration object
    Json::Value config;
    config["server"] = "example.com";
    config["port"] = 8080;

    // Convert the JSON object to a string
    Json::FastWriter writer;
    std::string jsonData = writer.write(config);

    // Send the JSON data to the server
    send(clientSocket, jsonData.c_str(), jsonData.length(), 0);

    close(clientSocket);

    return 0;
}