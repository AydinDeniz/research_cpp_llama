#include <iostream>
#include <vector>

// Function to find all unique paths from the top-left to the bottom-right corner of a matrix
void findPaths(std::vector<std::vector<int>>& matrix, int row, int col, std::vector<std::pair<int, int>>& path, std::vector<std::vector<std::pair<int, int>>>& paths) {
    int rows = matrix.size();
    int cols = matrix[0].size();

    // Base case: reached the bottom-right corner
    if (row == rows - 1 && col == cols - 1) {
        paths.push_back(path);
        return;
    }

    // Explore all possible directions (down and right)
    std::vector<std::pair<int, int>> directions = {{0, 1}, {1, 0}};

    for (const auto& direction : directions) {
        int newRow = row + direction.first;
        int newCol = col + direction.second;

        // Check if the new position is within the matrix bounds
        if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) {
            // Mark the current cell as visited
            matrix[row][col] = 1;

            // Add the current cell to the path
            path.push_back({row, col});

            // Recursively explore the new position
            findPaths(matrix, newRow, newCol, path, paths);

            // Backtrack: remove the current cell from the path and unmark it as visited
            path.pop_back();
            matrix[row][col] = 0;
        }
    }
}

// Function to print a path
void printPath(const std::vector<std::pair<int, int>>& path) {
    for (const auto& cell : path) {
        std::cout << "(" << cell.first << ", " << cell.second << ") ";
    }
    std::cout << std::endl;
}

int main() {
    int rows = 3;
    int cols = 3;

    // Create a matrix filled with zeros
    std::vector<std::vector<int>> matrix(rows, std::vector<int>(cols, 0));

    // Initialize the starting position and an empty path
    int startRow = 0;
    int startCol = 0;
    std::vector<std::pair<int, int>> path;

    // Initialize a vector to store all unique paths
    std::vector<std::vector<std::pair<int, int>>> paths;

    // Find all unique paths from the top-left to the bottom-right corner
    findPaths(matrix, startRow, startCol, path, paths);

    // Print all unique paths
    for (const auto& path : paths) {
        printPath(path);
    }

    return 0;
}