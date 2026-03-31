#include <iostream>
#include <string>
#include <unordered_map>
#include <mutex>
#include <thread>
#include <chrono>

// Structure to represent a cache entry
struct CacheEntry {
    std::string value;
    std::chrono::steady_clock::time_point expirationTime;
};

// Class to manage the cache
class Cache {
public:
    // Constructor to initialize the cache with a timeout
    Cache(int timeout) : timeout_(timeout) {}

    // Function to insert a value into the cache
    void insert(const std::string& key, const std::string& value) {
        // Lock the mutex to ensure thread safety
        std::lock_guard<std::mutex> lock(mutex_);

        // Create a new cache entry
        CacheEntry entry;
        entry.value = value;
        entry.expirationTime = std::chrono::steady_clock::now() + std::chrono::seconds(timeout_);

        // Insert the entry into the cache
        cache_[key] = entry;
    }

    // Function to retrieve a value from the cache
    std::string get(const std::string& key) {
        // Lock the mutex to ensure thread safety
        std::lock_guard<std::mutex> lock(mutex_);

        // Check if the key exists in the cache
        if (cache_.find(key) == cache_.end()) {
            return "";
        }

        // Get the cache entry
        CacheEntry& entry = cache_[key];

        // Check if the entry has expired
        if (std::chrono::steady_clock::now() > entry.expirationTime) {
            // Remove the expired entry from the cache
            cache_.erase(key);
            return "";
        }

        // Return the value of the entry
        return entry.value;
    }

    // Function to remove a value from the cache
    void remove(const std::string& key) {
        // Lock the mutex to ensure thread safety
        std::lock_guard<std::mutex> lock(mutex_);

        // Remove the entry from the cache
        cache_.erase(key);
    }

private:
    // Cache timeout in seconds
    int timeout_;
    // Cache data structure
    std::unordered_map<std::string, CacheEntry> cache_;
    // Mutex to ensure thread safety
    std::mutex mutex_;
};

int main() {
    // Create a cache with a timeout of 10 seconds
    Cache cache(10);

    // Insert a value into the cache
    cache.insert("key", "value");

    // Retrieve the value from the cache
    std::cout << cache.get("key") << std::endl;

    // Wait for 10 seconds to allow the entry to expire
    std::this_thread::sleep_for(std::chrono::seconds(10));

    // Try to retrieve the expired value from the cache
    std::cout << cache.get("key") << std::endl;

    return 0;
}