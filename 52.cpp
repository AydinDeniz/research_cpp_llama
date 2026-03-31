#include <iostream>
#include <string>
#include <openssl/hmac.h>
#include <openssl/sha.h>
#include <json/json.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Class to sign and verify JSON payloads using HMAC with SHA-256
class HMACSignature {
public:
    // Constructor
    HMACSignature(const std::string& secretKey) {
        secretKey_ = secretKey;
    }

    // Function to sign JSON payload
    std::string sign(const Json::Value& payload) {
        Json::FastWriter writer;
        std::string payloadString = writer.write(payload);

        unsigned char* signature = new unsigned char[EVP_MD_size(EVP_sha256())];
        unsigned int signatureLength = EVP_MD_size(EVP_sha256());

        HMAC_CTX* hmacCtx = HMAC_CTX_new();
        if (hmacCtx == nullptr) {
            handleError("Failed to create HMAC context");
        }

        if (HMAC_Init_ex(hmacCtx, secretKey_.c_str(), secretKey_.length(), EVP_sha256(), nullptr) != 1) {
            handleError("Failed to initialize HMAC context");
        }

        if (HMAC_Update(hmacCtx, (const unsigned char*)payloadString.c_str(), payloadString.length()) != 1) {
            handleError("Failed to update HMAC context");
        }

        if (HMAC_Final(hmacCtx, signature, &signatureLength) != 1) {
            handleError("Failed to finalize HMAC context");
        }

        HMAC_CTX_free(hmacCtx);

        std::string signatureString((char*)signature, signatureLength);
        delete[] signature;
        return signatureString;
    }

    // Function to verify JSON payload
    bool verify(const Json::Value& payload, const std::string& signature) {
        std::string expectedSignature = sign(payload);
        return expectedSignature == signature;
    }

private:
    std::string secretKey_;
};

int main() {
    std::string secretKey = "secret_key";
    HMACSignature hmac(secretKey);

    Json::Value payload;
    payload["key"] = "value";

    std::string signature = hmac.sign(payload);
    std::cout << "Signature: " << signature << std::endl;

    bool isValid = hmac.verify(payload, signature);
    std::cout << "Is Valid: " << (isValid ? "true" : "false") << std::endl;

    return 0;
}