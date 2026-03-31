#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <sstream>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Function to parse a URL-encoded string
std::map<std::string, std::string> parseUrlEncoded(const std::string& data) {
    std::map<std::string, std::string> fields;
    std::istringstream iss(data);
    std::string pair;

    while (std::getline(iss, pair, '&')) {
        std::size_t equalsPos = pair.find('=');
        if (equalsPos == std::string::npos) {
            handleError("Invalid URL-encoded data");
        }

        std::string fieldName = pair.substr(0, equalsPos);
        std::string fieldValue = pair.substr(equalsPos + 1);

        // URL-decode the field name and value
        for (std::size_t i = 0; i < fieldName.length(); ++i) {
            if (fieldName[i] == '+') {
                fieldName[i] = ' ';
            } else if (fieldName[i] == '%') {
                if (i + 2 >= fieldName.length()) {
                    handleError("Invalid URL-encoded data");
                }
                std::string hexCode = fieldName.substr(i + 1, 2);
                fieldName[i] = static_cast<char>(std::stoul(hexCode, 0, 16));
                fieldName.erase(i + 1, 2);
            }
        }

        for (std::size_t i = 0; i < fieldValue.length(); ++i) {
            if (fieldValue[i] == '+') {
                fieldValue[i] = ' ';
            } else if (fieldValue[i] == '%') {
                if (i + 2 >= fieldValue.length()) {
                    handleError("Invalid URL-encoded data");
                }
                std::string hexCode = fieldValue.substr(i + 1, 2);
                fieldValue[i] = static_cast<char>(std::stoul(hexCode, 0, 16));
                fieldValue.erase(i + 1, 2);
            }
        }

        fields[fieldName] = fieldValue;
    }

    return fields;
}

// Function to parse a multipart/form-data request body
std::map<std::string, std::string> parseMultipart(const std::string& data, const std::string& boundary) {
    std::map<std::string, std::string> fields;
    std::istringstream iss(data);
    std::string line;

    while (std::getline(iss, line)) {
        if (line.find("--" + boundary) == 0) {
            // Read the field headers
            std::string fieldName;
            while (std::getline(iss, line)) {
                if (line.find("Content-Disposition:") == 0) {
                    std::size_t namePos = line.find("name=");
                    if (namePos != std::string::npos) {
                        fieldName = line.substr(namePos + 5);
                        fieldName.erase(fieldName.find_last_not_of(" \t\r\n") + 1);
                        fieldName.erase(0, fieldName.find_first_not_of(" \t\r\n"));
                    }
                } else if (line.empty()) {
                    break;
                }
            }

            // Read the field value
            std::string fieldValue;
            while (std::getline(iss, line)) {
                if (line.find("--" + boundary) == 0) {
                    break;
                }
                fieldValue += line + "\n";
            }

            fields[fieldName] = fieldValue;
        }
    }

    return fields;
}

int main() {
    std::string requestBody;
    std::string contentType;

    // Read the request body and content type from the input
    std::cout << "Enter the request body: ";
    std::getline(std::cin, requestBody);
    std::cout << "Enter the content type: ";
    std::getline(std::cin, contentType);

    if (contentType.find("application/x-www-form-urlencoded") != std::string::npos) {
        std::map<std::string, std::string> fields = parseUrlEncoded(requestBody);
        for (const auto& field : fields) {
            std::cout << field.first << ": " << field.second << std::endl;
        }
    } else if (contentType.find("multipart/form-data") != std::string::npos) {
        std::size_t boundaryPos = contentType.find("boundary=");
        if (boundaryPos != std::string::npos) {
            std::string boundary = contentType.substr(boundaryPos + 8);
            std::map<std::string, std::string> fields = parseMultipart(requestBody, boundary);
            for (const auto& field : fields) {
                std::cout << field.first << ": " << field.second << std::endl;
            }
        } else {
            handleError("Invalid content type");
        }
    } else {
        handleError("Unsupported content type");
    }

    return 0;
}