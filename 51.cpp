#include <iostream>
#include <string>
#include <openssl/rsa.h>
#include <openssl/err.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Class to perform RSA key generation, encryption, and decryption
class RSAEncryption {
public:
    // Constructor
    RSAEncryption() {
        rsa_ = RSA_new();
        if (rsa_ == nullptr) {
            handleError("Failed to create RSA object");
        }
    }

    // Destructor
    ~RSAEncryption() {
        RSA_free(rsa_);
    }

    // Function to generate RSA key pair
    void generateKeyPair(int bits) {
        BIGNUM* exponent = BN_new();
        if (exponent == nullptr) {
            handleError("Failed to create exponent");
        }

        BN_set_word(exponent, 65537);
        if (RSA_generate_key_ex(rsa_, bits, exponent, nullptr) != 1) {
            handleError("Failed to generate key pair");
        }

        BN_free(exponent);
    }

    // Function to encrypt data
    std::string encrypt(const std::string& data) {
        unsigned char* encrypted = new unsigned char[RSA_size(rsa_)];
        int encryptedLength = RSA_public_encrypt(data.length(), (const unsigned char*)data.c_str(), encrypted, rsa_, RSA_PKCS1_OAEP_PADDING);
        if (encryptedLength == -1) {
            handleError("Failed to encrypt data");
        }

        std::string encryptedData((char*)encrypted, encryptedLength);
        delete[] encrypted;
        return encryptedData;
    }

    // Function to decrypt data
    std::string decrypt(const std::string& encryptedData) {
        unsigned char* decrypted = new unsigned char[RSA_size(rsa_)];
        int decryptedLength = RSA_private_decrypt(encryptedData.length(), (const unsigned char*)encryptedData.c_str(), decrypted, rsa_, RSA_PKCS1_OAEP_PADDING);
        if (decryptedLength == -1) {
            handleError("Failed to decrypt data");
        }

        std::string decryptedData((char*)decrypted, decryptedLength);
        delete[] decrypted;
        return decryptedData;
    }

private:
    RSA* rsa_;
};

int main() {
    RSAEncryption rsa;
    rsa.generateKeyPair(2048);

    std::string data = "Hello, World!";
    std::string encryptedData = rsa.encrypt(data);
    std::string decryptedData = rsa.decrypt(encryptedData);

    std::cout << "Encrypted Data: " << encryptedData << std::endl;
    std::cout << "Decrypted Data: " << decryptedData << std::endl;

    return 0;
}