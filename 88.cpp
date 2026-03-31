#include <iostream>
#include <vector>

// Class to represent a matrix
template <typename T>
class Matrix {
public:
    // Constructor to initialize the matrix
    Matrix(int rows, int cols) : rows_(rows), cols_(cols), data_(rows * cols) {}

    // Function to get the number of rows
    int getRows() const {
        return rows_;
    }

    // Function to get the number of columns
    int getCols() const {
        return cols_;
    }

    // Function to get an element at a specific position
    T& operator()(int row, int col) {
        return data_[row * cols_ + col];
    }

    // Function to get an element at a specific position (const version)
    const T& operator()(int row, int col) const {
        return data_[row * cols_ + col];
    }

    // Function to add two matrices
    Matrix<T> operator+(const Matrix<T>& other) const {
        Matrix<T> result(rows_, cols_);
        for (int i = 0; i < rows_; i++) {
            for (int j = 0; j < cols_; j++) {
                result(i, j) = (*this)(i, j) + other(i, j);
            }
        }
        return result;
    }

    // Function to multiply two matrices
    Matrix<T> operator*(const Matrix<T>& other) const {
        Matrix<T> result(rows_, other.getCols());
        for (int i = 0; i < rows_; i++) {
            for (int j = 0; j < other.getCols(); j++) {
                for (int k = 0; k < cols_; k++) {
                    result(i, j) += (*this)(i, k) * other(k, j);
                }
            }
        }
        return result;
    }

    // Function to transpose a matrix
    Matrix<T> transpose() const {
        Matrix<T> result(cols_, rows_);
        for (int i = 0; i < rows_; i++) {
            for (int j = 0; j < cols_; j++) {
                result(j, i) = (*this)(i, j);
            }
        }
        return result;
    }

private:
    // Number of rows
    int rows_;
    // Number of columns
    int cols_;
    // Matrix data
    std::vector<T> data_;
};

int main() {
    // Create two matrices
    Matrix<int> matrix1(2, 2);
    matrix1(0, 0) = 1;
    matrix1(0, 1) = 2;
    matrix1(1, 0) = 3;
    matrix1(1, 1) = 4;

    Matrix<int> matrix2(2, 2);
    matrix2(0, 0) = 5;
    matrix2(0, 1) = 6;
    matrix2(1, 0) = 7;
    matrix2(1, 1) = 8;

    // Add the two matrices
    Matrix<int> sum = matrix1 + matrix2;
    std::cout << "Sum:" << std::endl;
    for (int i = 0; i < sum.getRows(); i++) {
        for (int j = 0; j < sum.getCols(); j++) {
            std::cout << sum(i, j) << " ";
        }
        std::cout << std::endl;
    }

    // Multiply the two matrices
    Matrix<int> product = matrix1 * matrix2;
    std::cout << "Product:" << std::endl;
    for (int i = 0; i < product.getRows(); i++) {
        for (int j =