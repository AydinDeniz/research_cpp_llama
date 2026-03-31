#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <unordered_map>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Class to represent a cache entry
class CacheEntry {
public:
    // Constructor to initialize the cache entry
    CacheEntry(const std::string& url, const std::string& response) : url_(url), response_(response) {}

    // Function to get the URL
    std::string getUrl() const {
        return url_;
    }

    // Function to get the response
    std::string getResponse() const {
        return response_;
    }

private:
    // URL
    std::string url_;
    // Response
    std::string response_;
};

// Class to represent a cache
class Cache {
public:
    // Function to add a cache entry
    void addEntry(const CacheEntry& entry) {
        std::lock_guard<std::mutex> lock(mutex_);
        cache_[entry.getUrl()] = entry.getResponse();
    }

    // Function to get a cache entry
    std::string getEntry(const std::string& url) {
        std::lock_guard<std::mutex> lock(mutex_);
        auto it = cache_.find(url);
        if (it != cache_.end()) {
            return it->second;
        }
        return "";
    }

private:
    // Cache
    std::unordered_map<std::string, std::string> cache_;
    // Mutex
    std::mutex mutex_;
};

// Function to handle client requests
void handleClientRequest(int clientSocket, const std::string& targetServer, Cache& cache) {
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

    // Check if the response is cached
    std::string cachedResponse = cache.getEntry(url);
    if (!cachedResponse.empty()) {
        // Send the cached response to the client
        send(clientSocket, cachedResponse.c_str(), cachedResponse.size(), 0);
        close(clientSocket);
        return;
    }

    // Connect to the target server
    int targetSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (targetSocket < 0) {
        std::cerr << "Error creating target socket" << std::endl;
        close(clientSocket);
        return;
    }

    struct sockaddr_in targetAddress;
    targetAddress.sin_family = AF_INET;
    targetAddress.sin_port = htons(80);
    inet_pton(AF_INET, targetServer.c_str(), &targetAddress.sin_addr);

    if (connect(targetSocket, (struct sockaddr*)&targetAddress, sizeof(targetAddress)) < 0) {
        std::cerr << "Error connecting to target server" << std::endl;
        close(clientSocket);
        close(targetSocket);
        return;
    }

    // Send the client request to the target server
    send(targetSocket, request.c_str(), request.size(), 0);

    // Read the target server response
    std::string response;
    while (true) {
        bytesRead = read(targetSocket, buffer, 1024);
        if (bytesRead < 0) {
            std::cerr << "Error reading target server response" << std::endl;
            close(clientSocket);
            close(targetSocket);
            return;
        }

        if (bytesRead == 0) {
            break;
        }

        response += std::string(buffer, bytesRead);
    }

    // Cache the response
    cache.addEntry(CacheEntry(url, response));

    // Send the response to the client
    send(clientSocket, response.c_str(), response.size(), 0);

    // Close the sockets
    close(clientSocket);
    close(targetSocket);
}

int main() {
    // Create a cache
    Cache cache;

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

    std::cout << "Proxy server listening on port 8080..." << std::endl;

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
        std::thread thread(handleClientRequest, clientSocket, "127.0.0.1", std::ref(cache));
        thread.detach();
    }

    return 0;
}