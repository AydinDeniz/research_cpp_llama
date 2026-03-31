#include <iostream>
#include <string>
#include <vector>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <thread>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Structure to represent a client
struct Client {
    int socket;
    std::string name;
};

// Vector to store all connected clients
std::vector<Client> clients;

// Function to broadcast a message to all connected clients
void broadcastMessage(const std::string& message, int senderSocket) {
    for (const auto& client : clients) {
        if (client.socket != senderSocket) {
            send(client.socket, message.c_str(), message.length(), 0);
        }
    }
}

// Function to handle a client connection
void handleClient(int clientSocket) {
    std::string clientName;
    char buffer[1024];

    // Receive the client's name
    int bytesReceived = recv(clientSocket, buffer, 1024, 0);
    if (bytesReceived <= 0) {
        handleError("Failed to receive client name");
    }
    clientName = std::string(buffer, bytesReceived);

    // Add the client to the vector of connected clients
    clients.push_back({clientSocket, clientName});

    // Broadcast a message to all connected clients indicating the new client's arrival
    std::string arrivalMessage = clientName + " has joined the chat!";
    broadcastMessage(arrivalMessage, clientSocket);

    while (true) {
        // Receive a message from the client
        bytesReceived = recv(clientSocket, buffer, 1024, 0);
        if (bytesReceived <= 0) {
            break;
        }
        std::string message = std::string(buffer, bytesReceived);

        // Broadcast the message to all connected clients
        std::string formattedMessage = clientName + ": " + message;
        broadcastMessage(formattedMessage, clientSocket);
    }

    // Remove the client from the vector of connected clients
    for (auto it = clients.begin(); it != clients.end(); ++it) {
        if (it->socket == clientSocket) {
            clients.erase(it);
            break;
        }
    }

    // Broadcast a message to all connected clients indicating the client's departure
    std::string departureMessage = clientName + " has left the chat!";
    broadcastMessage(departureMessage, clientSocket);

    // Close the client socket
    close(clientSocket);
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

    std::cout << "Chat server listening on port " << portNumber << std::endl;

    while (true) {
        struct sockaddr_in clientAddress;
        socklen_t clientAddressLength = sizeof(clientAddress);
        int clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddress, &clientAddressLength);
        if (clientSocket < 0) {
            handleError("Failed to accept client connection");
        }

        // Handle the client connection in a separate thread
        std::thread clientThread(handleClient, clientSocket);
        clientThread.detach();
    }

    // Close the server socket
    close(serverSocket);

    return 0;
}
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int clientSocket, portNumber = 8080;
    struct sockaddr_in serverAddress;
    std::string clientName, message;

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

    // Get the client's name
    std::cout << "Enter your name: ";
    std::getline(std::cin, clientName);

    // Send the client's name to the server
    send(clientSocket, clientName.c_str(), clientName.length(), 0);

    while (true) {
        // Receive messages from the server
        char buffer[1024];
        int bytesReceived = recv(clientSocket, buffer, 1024, 0);
        if (bytesReceived <= 0) {
            break;
        }
        std::cout << std::string(buffer, bytesReceived) << std::endl;

        // Get a message from the client
        std::cout << "Enter a message: ";
        std::getline(std::cin, message);

        // Send the message to the server
        send(clientSocket, message.c_str(), message.length(), 0);
    }

    // Close the client socket
    close(clientSocket);

    return 0;
}