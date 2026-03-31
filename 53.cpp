#include <iostream>
#include <string>
#include <map>
#include <openssl/aes.h>
#include <openssl/err.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Class to securely store and retrieve credentials
class PasswordManager {
public:
    // Constructor
    PasswordManager(const std::string& masterPassword) {
        masterPassword_ = masterPassword;
        // Initialize AES encryption context
        aesCtx_ = EVP_CIPHER_CTX_new();
        if (aesCtx_ == nullptr) {
            handleError("Failed to create AES context");
        }
    }

    // Destructor
    ~PasswordManager() {
        EVP_CIPHER_CTX_free(aesCtx_);
    }

    // Function to add credentials
    void addCredentials(const std::string& service, const std::string& username, const std::string& password) {
        // Encrypt password using AES
        unsigned char* encryptedPassword = new unsigned char[password.length() + EVP_MAX_BLOCK_LENGTH];
        int encryptedPasswordLength = 0;
        if (EVP_EncryptInit_ex(aesCtx_, EVP_aes_256_cbc(), nullptr, (const unsigned char*)masterPassword_.c_str(), (const unsigned char*)masterPassword_.c_str()) != 1) {
            handleError("Failed to initialize AES encryption");
        }
        if (EVP_EncryptUpdate(aesCtx_, encryptedPassword, &encryptedPasswordLength, (const unsigned char*)password.c_str(), password.length()) != 1) {
            handleError("Failed to encrypt password");
        }
        if (EVP_EncryptFinal_ex(aesCtx_, encryptedPassword + encryptedPasswordLength, &encryptedPasswordLength) != 1) {
            handleError("Failed to finalize AES encryption");
        }

        // Store encrypted credentials
        credentials_[service] = std::make_pair(username, std::string((char*)encryptedPassword, encryptedPasswordLength));
        delete[] encryptedPassword;
    }

    // Function to retrieve credentials
    std::pair<std::string, std::string> getCredentials(const std::string& service) {
        // Check if service exists
        if (credentials_.find(service) == credentials_.end()) {
            handleError("Service not found");
        }

        // Decrypt password using AES
        unsigned char* decryptedPassword = new unsigned char[credentials_[service].second.length() + EVP_MAX_BLOCK_LENGTH];
        int decryptedPasswordLength = 0;
        if (EVP_DecryptInit_ex(aesCtx_, EVP_aes_256_cbc(), nullptr, (const unsigned char*)masterPassword_.c_str(), (const unsigned char*)masterPassword_.c_str()) != 1) {
            handleError("Failed to initialize AES decryption");
        }
        if (EVP_DecryptUpdate(aesCtx_, decryptedPassword, &decryptedPasswordLength, (const unsigned char*)credentials_[service].second.c_str(), credentials_[service].second.length()) != 1) {
            handleError("Failed to decrypt password");
        }
        if (EVP_DecryptFinal_ex(aesCtx_, decryptedPassword + decryptedPasswordLength, &decryptedPasswordLength) != 1) {
            handleError("Failed to finalize AES decryption");
        }

        // Return decrypted credentials
        std::pair<std::string, std::string> credentials = std::make_pair(credentials_[service].first, std::string((char*)decryptedPassword, decryptedPasswordLength));
        delete[] decryptedPassword;
        return credentials;
    }

private:
    std::string masterPassword_;
    EVP_CIPHER_CTX* aesCtx_;
    std::map<std::string, std::pair<std::string, std::string>> credentials_;
};

int main() {
    std::string masterPassword = "master_password";
    PasswordManager passwordManager(masterPassword);

    passwordManager.addCredentials("service1", "username1", "password1");
    passwordManager.addCredentials("service2", "username2", "password2");

    std::pair<std::string, std::string> credentials1 = passwordManager.getCredentials("service1");
    std::pair<std::string, std::string> credentials2 = passwordManager.getCredentials("service2");

    std::cout << "Service 1 Credentials: " << credentials1.first << ", " << credentials1.second << std::endl;
    std::cout << "Service 2 Credentials: " << credentials2.first << ", " << credentials2.second << std::endl;

    return 0;
}