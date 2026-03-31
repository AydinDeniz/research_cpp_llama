#include <iostream>
#include <string>
#include <json/json.h> // Requires jsoncpp library
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

// Function to handle JSON-RPC requests
Json::Value handleRequest(const Json::Value& request) {
    // Check if the request is valid
    if (!request.isMember("jsonrpc") || !request.isMember("method") || !request.isMember("id")) {
        Json::Value error;
        error["code"] = -32600;
        error["message"] = "Invalid Request";
        Json::Value response;
        response["jsonrpc"] = "2.0";
        response["error"] = error;
        response["id"] = request["id"];
        return response;
    }

    // Handle the request
    if (request["method"].asString() == "add") {
        // Get the parameters
        Json::Value params = request["params"];
        if (params.size() != 2) {
            Json::Value error;
            error["code"] = -32602;
            error["message"] = "Invalid params";
            Json::Value response;
            response["jsonrpc"] = "2.0";
            response["error"] = error;
            response["id"] = request["id"];
            return response;
        }

        // Perform the addition
        int result = params[0].asInt() + params[1].asInt();

        // Create the response
        Json::Value response;
        response["jsonrpc"] = "2.0";
        response["result"] = result;
        response["id"] = request["id"];
        return response;
    } else {
        Json::Value error;
        error["code"] = -32601;
        error["message"] = "Method not found";
        Json::Value response;
        response["jsonrpc"] = "2.0";
        response["error"] = error;
        response["id"] = request["id"];
        return response;
    }
}

int main() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddress, clientAddress;
    socklen_t clientAddressLength = sizeof(clientAddress);

    // Create server socket
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        std::cerr << "Error creating server socket." << std::endl;
        return 1;
    }

    // Set server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Bind server socket to address
    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Error binding server socket." << std::endl;
        return 1;
    }

    // Listen for incoming connections
    if (listen(serverSocket, 3) < 0) {
        std::cerr << "Error listening for incoming connections." << std::endl;
        return 1;
    }

    std::cout << "Server listening on port 8080..." << std::endl;

    while (true) {
        // Accept incoming connection
        clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddress, &clientAddressLength);
        if (clientSocket < 0) {
            std::cerr << "Error accepting incoming connection." << std::endl;
            continue;
        }

        // Receive request from client
        char buffer[1024];
        int bytesReceived = recv(clientSocket, buffer, 1024, 0);
        if (bytesReceived <= 0) {
            std::cerr << "Error receiving request from client." << std::endl;
            close(clientSocket);
            continue;
        }

        // Parse the request
        Json::Value request;
        Json::Reader reader;
        if (!reader.parse(buffer, request)) {
            std::cerr << "Error parsing request." << std::endl;
            close(clientSocket);
            continue;
        }

        // Handle the request
        Json::Value response = handleRequest(request);

        // Send the response to the client
        Json::StyledWriter writer;
        std::string responseString = writer.write(response);
        send(clientSocket, responseString.c_str(), responseString.size(), 0);

        // Close the client socket
        close(clientSocket);
    }

    return 0;
}