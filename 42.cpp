#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <openssl/aes.h>
#include <openssl/err.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Function to generate a key from a password
std::string generateKey(const std::string& password) {
    unsigned char salt[] = "salt";
    unsigned char key[32];
    PKCS5_PBKDF2_HMAC_SHA1(password.c_str(), password.length(),
                            salt, sizeof(salt), 1000, 32, key);
    return std::string((char*)key, 32);
}

// Function to encrypt a file
void encryptFile(const std::string& inputFile, const std::string& outputFile, const std::string& password) {
    std::ifstream input(inputFile, std::ios::binary);
    if (!input.is_open()) {
        handleError("Failed to open input file");
    }

    std::ofstream output(outputFile, std::ios::binary);
    if (!output.is_open()) {
        handleError("Failed to open output file");
    }

    std::string key = generateKey(password);
    AES_KEY aesKey;
    AES_set_encrypt_key((const unsigned char*)key.c_str(), 256, &aesKey);

    unsigned char buffer[1024];
    while (true) {
        input.read((char*)buffer, 1024);
        int bytesRead = input.gcount();
        if (bytesRead <= 0) {
            break;
        }

        unsigned char encrypted[1024];
        AES_encrypt(buffer, encrypted, &aesKey);
        output.write((char*)encrypted, bytesRead);
    }

    input.close();
    output.close();
}

// Function to decrypt a file
void decryptFile(const std::string& inputFile, const std::string& outputFile, const std::string& password) {
    std::ifstream input(inputFile, std::ios::binary);
    if (!input.is_open()) {
        handleError("Failed to open input file");
    }

    std::ofstream output(outputFile, std::ios::binary);
    if (!output.is_open()) {
        handleError("Failed to open output file");
    }

    std::string key = generateKey(password);
    AES_KEY aesKey;
    AES_set_decrypt_key((const unsigned char*)key.c_str(), 256, &aesKey);

    unsigned char buffer[1024];
    while (true) {
        input.read((char*)buffer, 1024);
        int bytesRead = input.gcount();
        if (bytesRead <= 0) {
            break;
        }

        unsigned char decrypted[1024];
        AES_decrypt(buffer, decrypted, &aesKey);
        output.write((char*)decrypted, bytesRead);
    }

    input.close();
    output.close();
}

int main() {
    int choice;
    std::string inputFile, outputFile, password;

    while (true) {
        std::cout << "1. Encrypt" << std::endl;
        std::cout << "2. Decrypt" << std::endl;
        std::cout << "3. Exit" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1:
                std::cout << "Enter input file: ";
                std::cin >> inputFile;
                std::cout << "Enter output file: ";
                std::cin >> outputFile;
                std::cout << "Enter password: ";
                std::cin >> password;
                encryptFile(inputFile, outputFile, password);
                std::cout << "Encryption successful!" << std::endl;
                break;
            case 2:
                std::cout << "Enter input file: ";
                std::cin >> inputFile;
                std::cout << "Enter output file: ";
                std::cin >> outputFile;
                std::cout << "Enter password: ";
                std::cin >> password;
                decryptFile(inputFile, outputFile, password);
                std::cout << "Decryption successful!" << std::endl;
                break;
            case 3:
                return 0;
            default:
                std::cout << "Invalid choice!" << std::endl;
        }
    }

    return 0;
}