#include <iostream>
#include <string>
#include <json/json.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to handle client requests
void handleClientRequest(int clientSocket) {
    // Read the client request
    char buffer[1024];
    int bytesRead = read(clientSocket, buffer, 1024);
    if (bytesRead < 0) {
        std::cerr << "Error reading client request" << std::endl;
        close(clientSocket);
        return;
    }

    // Parse the client request
    std::string request(buffer, bytesRead);
    Json::Value json;
    Json::Reader reader;
    if (!reader.parse(request, json)) {
        std::cerr << "Error parsing client request" << std::endl;
        close(clientSocket);
        return;
    }

    // Execute the requested operation
    std::string operation = json["operation"].asString();
    if (operation == "create_file") {
        // Create a new file
        std::string filename = json["filename"].asString();
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error creating file" << std::endl;
            close(clientSocket);
            return;
        }
        file.close();
    } else if (operation == "delete_file") {
        // Delete a file
        std::string filename = json["filename"].asString();
        if (remove(filename.c_str()) != 0) {
            std::cerr << "Error deleting file" << std::endl;
            close(clientSocket);
            return;
        }
    } else {
        std::cerr << "Unknown operation" << std::endl;
        close(clientSocket);
        return;
    }

    // Send a response to the client
    std::string response = "{\"status\":\"success\"}";
    send(clientSocket, response.c_str(), response.size(), 0);

    // Close the client socket
    close(clientSocket);
}

int main() {
    // Create a socket
    int socket = socket(AF_INET, SOCK_STREAM, 0);
    if (socket < 0) {
        std::cerr << "Error creating socket" << std::endl;
        return 1;
    }

    // Set up the server address
    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    // Bind the socket to the address and port
    if (bind(socket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Error binding socket" << std::endl;
        close(socket);
        return 1;
    }

    // Listen for incoming connections
    if (listen(socket, 3) < 0) {
        std::cerr << "Error listening for incoming connections" << std::endl;
        close(socket);
        return 1;
    }

    std::cout << "Server listening on port 8080..." << std::endl;

    while (true) {
        // Accept an incoming connection
        struct sockaddr_in clientAddress;
        socklen_t clientAddressLength = sizeof(clientAddress);
        int clientSocket = accept(socket, (struct sockaddr*)&clientAddress, &clientAddressLength);
        if (clientSocket < 0) {
            std::cerr << "Error accepting incoming connection" << std::endl;
            continue;
        }

        // Handle the client request in a separate thread
        std::thread thread(handleClientRequest, clientSocket);
        thread.detach();
    }

    return 0;
}