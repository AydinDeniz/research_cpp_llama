#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

// Class to represent a message queue
class MessageQueue {
public:
    // Constructor to initialize the message queue
    MessageQueue(int port) : port_(port) {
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

    // Function to start the message queue
    void start() {
        // Start the producer thread
        producerThread_ = std::thread([this] {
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

                // Add the message to the queue
                std::lock_guard<std::mutex> lock(mutex_);
                queue_.push(std::string(buffer, bytesReceived));

                // Notify the consumer thread
                conditionVariable_.notify_one();

                // Close the client socket
                close(clientSocket);
            }
        });

        // Start the consumer thread
        consumerThread_ = std::thread([this] {
            while (true) {
                // Wait for a message to be available
                std::unique_lock<std::mutex> lock(mutex_);
                conditionVariable_.wait(lock, [this] { return !queue_.empty(); });

                // Get the message from the queue
                std::string message = queue_.front();
                queue_.pop();

                // Process the message
                std::cout << "Received message: " << message << std::endl;

                // Unlock the mutex
                lock.unlock();
            }
        });
    }

    // Function to stop the message queue
    void stop() {
        // Stop the producer thread
        producerThread_.join();

        // Stop the consumer thread
        consumerThread_.join();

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
    // Producer thread
    std::thread producerThread_;
    // Consumer thread
    std::thread consumerThread_;
    // Mutex
    std::mutex mutex_;
    // Condition variable
    std::condition_variable conditionVariable_;
    // Message queue
    std::queue<std::string> queue_;
};

int main() {
    // Create a message queue
    MessageQueue messageQueue(8080);

    // Start the message queue
    messageQueue.start();

    // Wait for 10 seconds before stopping the message queue
    std::this_thread::sleep_for(std::chrono::seconds(10));

    // Stop the message queue
    messageQueue.stop();

    return 0;
}