#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <algorithm>

// Structure to represent a student's grade
struct Grade {
    std::string name;
    double score;
};

// Function to read CSV data from a file
std::vector<Grade> readCSV(const std::string& filename) {
    std::vector<Grade> grades;
    std::ifstream file(filename);
    std::string line, name, score;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::getline(ss, name, ',');
        std::getline(ss, score, ',');
        grades.push_back({name, std::stod(score)});
    }

    return grades;
}

// Function to calculate the average score
double calculateAverage(const std::vector<Grade>& grades) {
    double sum = 0.0;
    for (const auto& grade : grades) {
        sum += grade.score;
    }
    return sum / grades.size();
}

// Function to rank students based on their scores
std::vector<Grade> rankStudents(std::vector<Grade>& grades) {
    std::sort(grades.begin(), grades.end(), [](const Grade& a, const Grade& b) {
        return a.score > b.score;
    });

    for (size_t i = 0; i < grades.size(); ++i) {
        grades[i].score = i + 1; // Assign rank
    }

    return grades;
}

int main() {
    std::string filename = "grades.csv";
    std::vector<Grade> grades = readCSV(filename);

    double average = calculateAverage(grades);
    std::cout << "Average score: " << average << std::endl;

    std::vector<Grade> rankedGrades = rankStudents(grades);
    std::cout << "Ranked students:" << std::endl;
    for (const auto& grade : rankedGrades) {
        std::cout << grade.name << ": " << grade.score << std::endl;
    }

    return 0;
}