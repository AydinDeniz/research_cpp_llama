#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <string>

std::map<std::string, std::string> loadConfig(const std::string& filename) {
    std::map<std::string, std::string> config;
    std::ifstream file(filename);
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string key, value;
            if (std::getline(iss, key, '=') && std::getline(iss, value)) {
                config[key] = value;
            }
        }
        file.close();
    }
    return config;
}

int main() {
    std::map<std::string, std::string> config = loadConfig("config.txt");
    for (const auto& pair : config) {
        std::cout << pair.first << "=" << pair.second << std::endl;
    }
    return 0;
}