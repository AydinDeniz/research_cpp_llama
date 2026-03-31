#include <iostream>
#include <fstream>
#include <string>
#include <openssl/sha.h>
#include <dirent.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Function to compute SHA-512 hash of a file
std::string computeHash(const std::string& filePath) {
    std::ifstream file(filePath, std::ios::binary);
    if (!file.is_open()) {
        handleError("Failed to open file");
    }

    unsigned char hash[SHA512_DIGEST_LENGTH];
    SHA512_CTX sha512;
    SHA512_Init(&sha512);

    char buffer[4096];
    while (file.read(buffer, 4096)) {
        SHA512_Update(&sha512, buffer, file.gcount());
    }
    SHA512_Final(hash, &sha512);

    std::string hashString;
    for (int i = 0; i < SHA512_DIGEST_LENGTH; ++i) {
        char hex[3];
        sprintf(hex, "%02x", hash[i]);
        hashString += hex;
    }

    return hashString;
}

// Function to verify integrity of files in a directory
void verifyIntegrity(const std::string& directory) {
    DIR* dir;
    struct dirent* ent;
    if ((dir = opendir(directory.c_str())) == nullptr) {
        handleError("Failed to open directory");
    }

    while ((ent = readdir(dir)) != nullptr) {
        std::string filePath = directory + "/" + ent->d_name;
        std::string hash = computeHash(filePath);
        std::cout << "File: " << ent->d_name << ", Hash: " << hash << std::endl;
    }

    closedir(dir);
}

// Function to compare two SHA-512 hashes
bool compareHashes(const std::string& hash1, const std::string& hash2) {
    return hash1 == hash2;
}

int main() {
    std::string directory = "/path/to/directory";
    verifyIntegrity(directory);

    std::string file1 = "/path/to/file1";
    std::string file2 = "/path/to/file2";
    std::string hash1 = computeHash(file1);
    std::string hash2 = computeHash(file2);

    if (compareHashes(hash1, hash2)) {
        std::cout << "Files are identical" << std::endl;
    } else {
        std::cout << "Files are different" << std::endl;
    }

    return 0;
}