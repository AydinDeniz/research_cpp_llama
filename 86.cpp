#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

// Class to represent a distributed counter
class DistributedCounter {
public:
    // Constructor to initialize the distributed counter
    DistributedCounter(int port) : port_(port), counter_(0) {
        // Create a socket
        socket_ = socket(AF_INET, SOCK_STREAM, 0);
        if (socket_ < 0) {
            std::cerr << "Error creating socket" << std::endl;
            exit(1);
        }

        // Set up the server address
        serverAddress_.sin_family = AF_INET;
        serverAddress_.sin_port = htons(port_);
        serverAddress_.sin_addr.s_addr = INADDR_ANY;

        // Bind the socket to the address
        if (bind(socket_, (struct sockaddr*)&serverAddress_, sizeof(serverAddress_)) < 0) {
            std::cerr << "Error binding socket" << std::endl;
            exit(1);
        }

        // Listen for connections
        if (listen(socket_, 5) < 0) {
            std::cerr << "Error listening for connections" << std::endl;
            exit(1);
        }
    }

    // Function to start the distributed counter
    void start() {
        // Start the server thread
        serverThread_ = std::thread([this] {
            while (true) {
                // Accept a connection
                struct sockaddr_in clientAddress;
                socklen_t clientLength = sizeof(clientAddress);
                int clientSocket = accept(socket_, (struct sockaddr*)&clientAddress, &clientLength);
                if (clientSocket < 0) {
                    std::cerr << "Error accepting connection" << std::endl;
                    continue;
                }

                // Receive a message from the client
                char buffer[1024];
                int bytesReceived = recv(clientSocket, buffer, 1024, 0);
                if (bytesReceived < 0) {
                    std::cerr << "Error receiving message" << std::endl;
                    close(clientSocket);
                    continue;
                }

                // Process the message
                std::string message(buffer, bytesReceived);
                if (message == "increment") {
                    // Increment the counter
                    std::lock_guard<std::mutex> lock(mutex_);
                    counter_++;
                } else if (message == "read") {
                    // Send the counter value to the client
                    std::lock_guard<std::mutex> lock(mutex_);
                    std::string counterValue = std::to_string(counter_);
                    send(clientSocket, counterValue.c_str(), counterValue.size(), 0);
                }

                // Close the client socket
                close(clientSocket);
            }
        });
    }

    // Function to stop the distributed counter
    void stop() {
        // Stop the server thread
        serverThread_.join();

        // Close the socket
        close(socket_);
    }

private:
    // Port number
    int port_;
    // Socket
    int socket_;
    // Server address
    struct sockaddr_in serverAddress_;
    // Server thread
    std::thread serverThread_;
    // Mutex
    std::mutex mutex_;
    // Counter value
    int counter_;
};

// Function to increment the counter
void incrementCounter(int port) {
    // Create a socket
    int socket = socket(AF_INET, SOCK_STREAM, 0);
    if (socket < 0) {
        std::cerr << "Error creating socket" << std::endl;
        return;
    }

    // Set up the server address
    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Connect to the server
    if (connect(socket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Error connecting to server" << std::endl;
        close(socket);
        return;
    }

    // Send an increment message to the server
    std::string message = "increment";
    send(socket, message.c_str(), message.size(), 0);

    // Close the socket
    close(socket);
}

// Function to read the counter value
void readCounter(int port) {
    // Create a socket
    int socket = socket(AF_INET, SOCK_STREAM, 0);
    if (socket < 0) {
        std::cerr << "Error creating socket" << std::endl;
        return;
    }

    // Set up the server address
    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(port);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    // Connect to the server
    if (connect(socket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        std::cerr << "Error connecting to server" << std::endl;
        close(socket);
        return;
    }

    // Send a read message to the server
    std::string message = "read";
    send(socket, message.c_str(), message.size(), 0);

    // Receive the counter value from the server
    char buffer[1024];
    int bytesReceived = recv(socket, buffer, 1024, 0);
    if (bytesReceived < 0) {
        std::cerr << "Error receiving counter value" << std::endl;
        close(socket);
        return;
    }

    // Print the counter value
    std::string counterValue(buffer, bytesReceived);
    std::cout << "Counter value: " << counterValue << std::endl;

    // Close the socket
    close(socket);
}

int main() {
    // Create a distributed counter
    DistributedCounter counter(8080);

    // Start the distributed counter
    counter.start();

    // Increment the counter
    incrementCounter(8080);

    // Read the counter value
    readCounter(8080);

    // Stop the distributed counter
    counter.stop();

    return 0;
}