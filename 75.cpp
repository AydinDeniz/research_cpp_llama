#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

// Structure to hold client information
struct Client {
    int socket;
    std::string name;
};

// Function to handle client connections
void handleClient(Client client, std::vector<Client>& clients, std::mutex& mutex, std::condition_variable& cv) {
    char buffer[256];

    while (true) {
        // Receive message from client
        int bytesReceived = recv(client.socket, buffer, 256, 0);
        if (bytesReceived <= 0) {
            break;
        }

        // Broadcast message to all clients
        std::string message(buffer, bytesReceived);
        {
            std::lock_guard<std::mutex> lock(mutex);
            for (const auto& c : clients) {
                if (c.socket != client.socket) {
                    send(c.socket, message.c_str(), message.size(), 0);
                }
            }
        }
    }

    // Remove client from list and notify other threads
    {
        std::lock_guard<std::mutex> lock(mutex);
        for (auto it = clients.begin(); it != clients.end(); ++it) {
            if (it->socket == client.socket) {
                clients.erase(it);
                break;
            }
        }
    }
    cv.notify_all();

    // Close client socket
    close(client.socket);
}

int main() {
    int serverSocket, clientSocket;
    struct sockaddr_in serverAddress, clientAddress;
    socklen_t clientAddressLength = sizeof(clientAddress);
    std::vector<Client> clients;
    std::mutex mutex;
    std::condition_variable cv;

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

        // Add client to list
        Client client;
        client.socket = clientSocket;
        client.name = "Client";
        {
            std::lock_guard<std::mutex> lock(mutex);
            clients.push_back(client);
        }

        // Handle client connection in separate thread
        std::thread clientThread(handleClient, client, std::ref(clients), std::ref(mutex), std::ref(cv));
        clientThread.detach();
    }

    return 0;
}