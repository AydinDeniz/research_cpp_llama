#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

// Structure to represent a record
struct Record {
    std::string key;
    std::string value;
};

// Class to manage the key-value database
class Database {
public:
    // Constructor to open the database file
    Database(const std::string& filename) : filename_(filename) {
        // Open the database file
        file_.open(filename_, std::ios_base::binary | std::ios_base::in | std::ios_base::out);
        if (!file_.is_open()) {
            // Create the database file if it does not exist
            file_.open(filename_, std::ios_base::binary | std::ios_base::out);
            file_.close();
            file_.open(filename_, std::ios_base::binary | std::ios_base::in | std::ios_base::out);
        }

        // Load the index from the database file
        loadIndex();
    }

    // Destructor to close the database file
    ~Database() {
        // Save the index to the database file
        saveIndex();
        file_.close();
    }

    // Function to insert a record into the database
    void insert(const std::string& key, const std::string& value) {
        // Check if the key already exists
        if (index_.find(key) != index_.end()) {
            std::cerr << "Key already exists." << std::endl;
            return;
        }

        // Create a new record
        Record record;
        record.key = key;
        record.value = value;

        // Write the record to the database file
        file_.seekp(0, std::ios_base::end);
        file_.write((char*)&record, sizeof(Record));

        // Update the index
        index_[key] = file_.tellp();
    }

    // Function to update a record in the database
    void update(const std::string& key, const std::string& value) {
        // Check if the key exists
        if (index_.find(key) == index_.end()) {
            std::cerr << "Key does not exist." << std::endl;
            return;
        }

        // Read the existing record from the database file
        file_.seekg(index_[key]);
        Record record;
        file_.read((char*)&record, sizeof(Record));

        // Update the record
        record.value = value;

        // Write the updated record to the database file
        file_.seekp(index_[key]);
        file_.write((char*)&record, sizeof(Record));
    }

    // Function to delete a record from the database
    void remove(const std::string& key) {
        // Check if the key exists
        if (index_.find(key) == index_.end()) {
            std::cerr << "Key does not exist." << std::endl;
            return;
        }

        // Remove the record from the index
        index_.erase(key);
    }

    // Function to lookup a record in the database
    std::string lookup(const std::string& key) {
        // Check if the key exists
        if (index_.find(key) == index_.end()) {
            std::cerr << "Key does not exist." << std::endl;
            return "";
        }

        // Read the record from the database file
        file_.seekg(index_[key]);
        Record record;
        file_.read((char*)&record, sizeof(Record));

        // Return the value of the record
        return record.value;
    }

private:
    // Function to load the index from the database file
    void loadIndex() {
        // Read the index from the database file
        file_.seekg(0);
        while (true) {
            Record record;
            file_.read((char*)&record, sizeof(Record));
            if (file_.eof()) {
                break;
            }
            index_[record.key] = file_.tellg();
        }
    }

    // Function to save the index to the database file
    void saveIndex() {
        // Write the index to the database file
        file_.seekp(0);
        for (const auto& pair : index_) {
            Record record;
            record.key = pair.first;
            file_.write((char*)&record, sizeof(Record));
        }
    }

    // Database file
    std::fstream file_;
    // Index of records
    std::unordered_map<std::string, std::streampos> index_;
    // Filename of the database file
    std::string filename_;
};

int main() {
    // Create a database
    Database database("database.bin");

    // Insert some records
    database.insert("key1", "value1");
    database.insert("key2", "value2");

    // Update a record
    database.update("key1", "new_value1");

    // Delete a record
    database.remove("key2");

    // Lookup a record
    std::cout << database.lookup("key1") << std::endl;

    return 0;
}