#include <iostream>
#include <list>
#include <unordered_map>

// Class to implement a cache with LRU eviction policy
class LRUCache {
public:
    // Constructor to initialize the cache with a given capacity
    LRUCache(int capacity) : capacity_(capacity) {}

    // Method to insert a key-value pair into the cache
    void insert(const std::string& key, const std::string& value) {
        // Check if the key already exists in the cache
        if (cache_.find(key) != cache_.end()) {
            // If the key exists, remove it from the list and update its value
            auto it = cache_[key];
            list_.erase(it);
            list_.push_front(std::make_pair(key, value));
            cache_[key] = list_.begin();
        } else {
            // If the key does not exist, add it to the cache
            if (list_.size() >= capacity_) {
                // If the cache is full, remove the least recently used item
                auto it = list_.end();
                --it;
                cache_.erase(it->first);
                list_.pop_back();
            }
            list_.push_front(std::make_pair(key, value));
            cache_[key] = list_.begin();
        }
    }

    // Method to retrieve a value from the cache by its key
    std::string get(const std::string& key) {
        // Check if the key exists in the cache
        if (cache_.find(key) != cache_.end()) {
            // If the key exists, move it to the front of the list and return its value
            auto it = cache_[key];
            list_.splice(list_.begin(), list_, it);
            return it->second;
        } else {
            // If the key does not exist, return an empty string
            return "";
        }
    }

    // Method to remove a key-value pair from the cache
    void remove(const std::string& key) {
        // Check if the key exists in the cache
        if (cache_.find(key) != cache_.end()) {
            // If the key exists, remove it from the list and the cache
            auto it = cache_[key];
            list_.erase(it);
            cache_.erase(key);
        }
    }

private:
    int capacity_;
    std::list<std::pair<std::string, std::string>> list_;
    std::unordered_map<std::string, std::list<std::pair<std::string, std::string>>::iterator> cache_;
};

int main() {
    // Create an instance of the LRUCache class with a capacity of 3
    LRUCache cache(3);

    // Insert key-value pairs into the cache
    cache.insert("key1", "value1");
    cache.insert("key2", "value2");
    cache.insert("key3", "value3");

    // Retrieve values from the cache
    std::cout << cache.get("key1") << std::endl;  // Output: value1
    std::cout << cache.get("key2") << std::endl;  // Output: value2

    // Insert a new key-value pair, which will evict the least recently used item
    cache.insert("key4", "value4");

    // Retrieve values from the cache
    std::cout << cache.get("key3") << std::endl;  // Output: (empty string)
    std::cout << cache.get("key4") << std::endl;  // Output: value4

    return 0;
}