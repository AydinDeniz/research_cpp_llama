#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>

// Configuration manager class
class ConfigurationManager {
public:
    // Constructor to load configuration from file
    ConfigurationManager(const std::string& filename) {
        loadConfiguration(filename);
    }

    // Function to load configuration from file
    void loadConfiguration(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error opening configuration file." << std::endl;
            return;
        }

        std::string line;
        std::string section;
        while (std::getline(file, line)) {
            // Remove leading and trailing whitespace
            line.erase(0, line.find_first_not_of(" \t"));
            line.erase(line.find_last_not_of(" \t") + 1);

            // Skip empty lines and comments
            if (line.empty() || line[0] == ';') {
                continue;
            }

            // Parse section headers
            if (line[0] == '[' && line[line.size() - 1] == ']') {
                section = line.substr(1, line.size() - 2);
                configuration[section] = {};
                continue;
            }

            // Parse key-value pairs
            size_t equalsIndex = line.find('=');
            if (equalsIndex != std::string::npos) {
                std::string key = line.substr(0, equalsIndex);
                std::string value = line.substr(equalsIndex + 1);
                configuration[section][key] = value;
            }
        }

        file.close();
    }

    // Function to get a value by section and key
    std::string getValue(const std::string& section, const std::string& key) {
        if (configuration.find(section) != configuration.end()) {
            if (configuration[section].find(key) != configuration[section].end()) {
                return configuration[section][key];
            }
        }

        return "";
    }

private:
    // Nested map to store configuration sections and key-value pairs
    std::map<std::string, std::map<std::string, std::string>> configuration;
};

int main() {
    ConfigurationManager config("example.ini");
    std::cout << "Value: " << config.getValue("section1", "key1") << std::endl;
    return 0;
}