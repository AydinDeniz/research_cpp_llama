#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <stdexcept>

// Function to split a string into a vector of strings based on a delimiter
std::vector<std::string> splitString(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }

    return tokens;
}

// Function to read numeric data from a CSV file into a 2D vector
std::vector<std::vector<double>> readCSVFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Error opening CSV file.");
    }

    std::vector<std::vector<double>> data;
    std::string line;

    while (std::getline(file, line)) {
        std::vector<std::string> tokens = splitString(line, ',');
        std::vector<double> row;

        for (const auto& token : tokens) {
            try {
                row.push_back(std::stod(token));
            } catch (const std::invalid_argument& e) {
                throw std::runtime_error("Invalid numeric data in CSV file.");
            }
        }

        data.push_back(row);
    }

    file.close();
    return data;
}

// Function to calculate column averages
std::vector<double> calculateColumnAverages(const std::vector<std::vector<double>>& data) {
    if (data.empty()) {
        throw std::runtime_error("No data to calculate averages.");
    }

    size_t numColumns = data[0].size();
    std::vector<double> averages(numColumns, 0.0);

    for (const auto& row : data) {
        if (row.size() != numColumns) {
            throw std::runtime_error("Inconsistent number of columns in data.");
        }

        for (size_t i = 0; i < numColumns; ++i) {
            averages[i] += row[i];
        }
    }

    for (auto& average : averages) {
        average /= data.size();
    }

    return averages;
}

int main() {
    std::string filename = "data.csv";

    try {
        std::vector<std::vector<double>> data = readCSVFile(filename);
        std::vector<double> averages = calculateColumnAverages(data);

        std::cout << "Column Averages:" << std::endl;
        for (size_t i = 0; i < averages.size(); ++i) {
            std::cout << "Column " << i + 1 << ": " << averages[i] << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}