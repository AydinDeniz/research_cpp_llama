#include <iostream>
#include <string>
#include <unordered_map>
#include <thread>
#include <chrono>
#include <fstream>
#include <json/json.h> // Requires jsoncpp library

// Class to manage user session data
class SessionManager {
public:
    // Constructor to initialize the session manager
    SessionManager(const std::string& backupFile, int backupInterval)
        : backupFile_(backupFile), backupInterval_(backupInterval) {
        // Load existing session data from backup file
        loadBackup();

        // Start the backup thread
        backupThread_ = std::thread([this] {
            while (true) {
                // Save session data to backup file
                saveBackup();

                // Sleep for the backup interval
                std::this_thread::sleep_for(std::chrono::seconds(backupInterval_));
            }
        });
    }

    // Destructor to stop the backup thread
    ~SessionManager() {
        // Stop the backup thread
        backupThread_.join();
    }

    // Function to add a new user session
    void addSession(const std::string& userId, const std::string& data) {
        // Lock the mutex to ensure thread safety
        std::lock_guard<std::mutex> lock(mutex_);

        // Add the session data to the map
        sessions_[userId] = data;
    }

    // Function to get a user's session data
    std::string getSession(const std::string& userId) {
        // Lock the mutex to ensure thread safety
        std::lock_guard<std::mutex> lock(mutex_);

        // Check if the user has a session
        if (sessions_.find(userId) == sessions_.end()) {
            return "";
        }

        // Return the session data
        return sessions_[userId];
    }

    // Function to remove a user's session
    void removeSession(const std::string& userId) {
        // Lock the mutex to ensure thread safety
        std::lock_guard<std::mutex> lock(mutex_);

        // Remove the session data from the map
        sessions_.erase(userId);
    }

private:
    // Function to load existing session data from backup file
    void loadBackup() {
        // Check if the backup file exists
        std::ifstream file(backupFile_);
        if (!file.is_open()) {
            return;
        }

        // Parse the JSON data from the backup file
        Json::Value jsonData;
        Json::Reader reader;
        reader.parse(file, jsonData);

        // Load the session data into the map
        for (const auto& pair : jsonData.getMemberNames()) {
            sessions_[pair] = jsonData[pair].asString();
        }
    }

    // Function to save session data to backup file
    void saveBackup() {
        // Lock the mutex to ensure thread safety
        std::lock_guard<std::mutex> lock(mutex_);

        // Create a JSON object to store the session data
        Json::Value jsonData;
        for (const auto& pair : sessions_) {
            jsonData[pair.first] = pair.second;
        }

        // Write the JSON data to the backup file
        std::ofstream file(backupFile_);
        file << jsonData;
    }

    // Backup file path
    std::string backupFile_;
    // Backup interval in seconds
    int backupInterval_;
    // Map to store user session data
    std::unordered_map<std::string, std::string> sessions_;
    // Mutex to ensure thread safety
    std::mutex mutex_;
    // Backup thread
    std::thread backupThread_;
};

int main() {
    // Create a session manager with a backup file and interval
    SessionManager sessionManager("backup.json", 60);

    // Add some user sessions
    sessionManager.addSession("user1", "data1");
    sessionManager.addSession("user2", "data2");

    // Get a user's session data
    std::cout << sessionManager.getSession("user1") << std::endl;

    // Remove a user's session
    sessionManager.removeSession("user2");

    return 0;
}