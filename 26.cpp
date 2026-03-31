#include <iostream>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>

// Class to wrap a raw socket descriptor
class Socket {
public:
    // Constructor to create a new socket
    Socket(int domain, int type, int protocol) {
        descriptor_ = socket(domain, type, protocol);
        if (descriptor_ == -1) {
            throw std::runtime_error("Failed to create socket");
        }
    }

    // Constructor to wrap an existing socket descriptor
    Socket(int descriptor) : descriptor_(descriptor) {
        if (descriptor_ == -1) {
            throw std::runtime_error("Invalid socket descriptor");
        }
    }

    // Destructor to close the socket
    ~Socket() {
        close(descriptor_);
    }

    // Get the underlying socket descriptor
    int getDescriptor() const {
        return descriptor_;
    }

    // Disable copying and moving
    Socket(const Socket&) = delete;
    Socket(Socket&&) = delete;
    Socket& operator=(const Socket&) = delete;
    Socket& operator=(Socket&&) = delete;

private:
    int descriptor_;
};

int main() {
    try {
        // Create a new socket
        Socket socket(AF_INET, SOCK_STREAM, 0);
        std::cout << "Socket created with descriptor " << socket.getDescriptor() << std::endl;

        // Use the socket...
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}