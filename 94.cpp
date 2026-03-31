#include <iostream>
#include <string>
#include <fstream>

// Function to parse a JSON file and extract fields
void parseJsonFile(const std::string& filePath) {
    // Open the JSON file
    std::ifstream jsonFile(filePath);
    if (!jsonFile.is_open()) {
        std::cerr << "Error opening JSON file" << std::endl;
        return;
    }

    // Read the JSON file
    std::string json;
    std::string line;
    while (std::getline(jsonFile, line)) {
        json += line;
    }
    jsonFile.close();

    // Parse the JSON
    size_t pos = 0;
    while ((pos = json.find("{")) != std::string::npos) {
        size_t endPos = json.find("}", pos);
        if (endPos == std::string::npos) {
            std::cerr << "Error parsing JSON" << std::endl;
            return;
        }

        // Extract the fields
        size_t fieldPos = pos + 1;
        while (fieldPos < endPos) {
            size_t colonPos = json.find(":", fieldPos);
            if (colonPos == std::string::npos || colonPos > endPos) {
                std::cerr << "Error parsing JSON" << std::endl;
                return;
            }

            std::string fieldName = json.substr(fieldPos, colonPos - fieldPos);
            fieldName.erase(0, fieldName.find_first_not_of(" \t"));
            fieldName.erase(fieldName.find_last_not_of(" \t") + 1);

            size_t fieldValuePos = colonPos + 1;
            size_t fieldValueEndPos = json.find(",", fieldValuePos);
            if (fieldValueEndPos == std::string::npos || fieldValueEndPos > endPos) {
                fieldValueEndPos = endPos;
            }

            std::string fieldValue = json.substr(fieldValuePos, fieldValueEndPos - fieldValuePos);
            fieldValue.erase(0, fieldValue.find_first_not_of(" \t"));
            fieldValue.erase(fieldValue.find_last_not_of(" \t") + 1);

            // Print the field
            std::cout << fieldName << ": " << fieldValue << std::endl;

            fieldPos = fieldValueEndPos + 1;
        }

        pos = endPos + 1;
    }
}

int main() {
    // Get the JSON file path from the user
    std::string filePath;
    std::cout << "Enter the JSON file path: ";
    std::cin >> filePath;

    // Parse the JSON file
    parseJsonFile(filePath);

    return 0;
}