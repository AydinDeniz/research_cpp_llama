#include <iostream>
#include <string>
#include <fstream>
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
    size_t pos = request.find(" ");
    if (pos == std::string::npos) {
        std::cerr << "Error parsing client request" << std::endl;
        close(clientSocket);
        return;
    }

    std::string method = request.substr(0, pos);
    request.erase(0, pos + 1);
    pos = request.find(" ");
    if (pos == std::string::npos) {
        std::cerr << "Error parsing client request" << std::endl;
        close(clientSocket);
        return;
    }

    std::string url = request.substr(0, pos);
    request.erase(0, pos + 1);

    // Check if the request is a POST request
    if (method == "POST") {
        // Read the request body
        std::string requestBody;
        while (true) {
            bytesRead = read(clientSocket, buffer, 1024);
            if (bytesRead < 0) {
                std::cerr << "Error reading request body" << std::endl