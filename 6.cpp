#include <iostream>

class DynamicArray {
public:
    DynamicArray(size_t initialCapacity = 1) : capacity_(initialCapacity), size_(0) {
        data_ = new int[capacity_];
    }

    ~DynamicArray() {
        delete[] data_;
    }

    void push_back(int element) {
        if (size_ == capacity_) {
            resize(2 * capacity_);
        }
        data_[size_++] = element;
    }

    int operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[index];
    }

    int& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[index];
    }

    size_t size() const {
        return size_;
    }

    size_t capacity() const {
        return capacity_;
    }

private:
    void resize(size_t newCapacity) {
        int* newData = new int[newCapacity];
        for (size_t i = 0; i < size_; ++i) {
            newData[i] = data_[i];
        }
        delete[] data_;
        data_ = newData;
        capacity_ = newCapacity;
    }

    int* data_;
    size_t capacity_;
    size_t size_;
};

int main() {
    DynamicArray array;
    array.push_back(10);
    array.push_back(20);
    array.push_back(30);

    for (size_t i = 0; i < array.size(); ++i) {
        std::cout << array[i] << " ";
    }
    std::cout << std::endl;

    return 0;
}