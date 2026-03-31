#include <iostream>
#include <string>
#include <openssl/aes.h>
#include <openssl/err.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Function to generate a random shared key
std::string generateSharedKey() {
    unsigned char key[32];
    RAND_bytes(key, 32);
    std::string sharedKey((char*)key, 32);
    return sharedKey;
}

// Function to encrypt a message using AES
std::string encryptMessage(const std::string& message, const std::string& sharedKey) {
    unsigned char* encryptedMessage = new unsigned char[message.length() + EVP_MAX_BLOCK_LENGTH];
    int encryptedMessageLength = 0;

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (ctx == nullptr) {
        handleError("Failed to create EVP context");
    }

    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, (const unsigned char*)sharedKey.c_str(), (const unsigned char*)sharedKey.c_str()) != 1) {
        handleError("Failed to initialize EVP encryption");
    }

    if (EVP_EncryptUpdate(ctx, encryptedMessage, &encryptedMessageLength, (const unsigned char*)message.c_str(), message.length()) != 1) {
        handleError("Failed to encrypt message");
    }

    if (EVP_EncryptFinal_ex(ctx, encryptedMessage + encryptedMessageLength, &encryptedMessageLength) != 1) {
        handleError("Failed to finalize EVP encryption");
    }

    EVP_CIPHER_CTX_free(ctx);

    std::string encryptedMessageString((char*)encryptedMessage, encryptedMessageLength);
    delete[] encryptedMessage;
    return encryptedMessageString;
}

// Function to decrypt a message using AES
std::string decryptMessage(const std::string& encryptedMessage, const std::string& sharedKey) {
    unsigned char* decryptedMessage = new unsigned char[encryptedMessage.length() + EVP_MAX_BLOCK_LENGTH];
    int decryptedMessageLength = 0;

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (ctx == nullptr) {
        handleError("Failed to create EVP context");
    }

    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), nullptr, (const unsigned char*)sharedKey.c_str(), (const unsigned char*)sharedKey.c_str()) != 1) {
        handleError("Failed to initialize EVP decryption");
    }

    if (EVP_DecryptUpdate(ctx, decryptedMessage, &decryptedMessageLength, (const unsigned char*)encryptedMessage.c_str(), encryptedMessage.length()) != 1) {
        handleError("Failed to decrypt message");
    }

    if (EVP_DecryptFinal_ex(ctx, decryptedMessage + decryptedMessageLength, &decryptedMessageLength) != 1) {
        handleError("Failed to finalize EVP decryption");
    }

    EVP_CIPHER_CTX_free(ctx);

    std::string decryptedMessageString((char*)decryptedMessage, decryptedMessageLength);
    delete[] decryptedMessage;
    return decryptedMessageString;
}

// Function to transmit a message over TCP
void transmitMessage(const std::string& message, const std::string& sharedKey, int sockfd) {
    std::string encryptedMessage = encryptMessage(message, sharedKey);
    send(sockfd, encryptedMessage.c_str(), encryptedMessage.length(), 0);
}

// Function to receive a message over TCP
std::string receiveMessage(const std::string& sharedKey, int sockfd) {
    char buffer[1024];
    int bytesReceived = recv(sockfd, buffer, 1024, 0);
    std::string encryptedMessage(buffer, bytesReceived);
    return decryptMessage(encryptedMessage, sharedKey);
}

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        handleError("Failed to create socket");
    }

    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        handleError("Failed to connect to server");
    }

    std::string sharedKey = generateSharedKey();
    std::string message = "Hello, World!";
    transmitMessage(message, sharedKey, sockfd);

    std::string receivedMessage = receiveMessage(sharedKey, sockfd);
    std::cout << "Received Message: " << receivedMessage << std::endl;

    close(sockfd);
    return 0;
}