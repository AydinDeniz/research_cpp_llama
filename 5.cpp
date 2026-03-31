#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <iomanip>

class Logger {
public:
    Logger(const std::string& filename, size_t maxSize = 10 * 1024 * 1024)
        : filename_(filename), maxSize_(maxSize), currentSize_(0) {}

    void log(const std::string& message) {
        std::ofstream file(filename_, std::ios::app);
        if (file.is_open()) {
            std::time_t now = std::time(nullptr);
            std::tm* ltm = std::localtime(&now);
            file << std::put_time(ltm, "%Y-%m-%d %H:%M:%S") << " " << message << std::endl;
            currentSize_ += message.length() + 20; // approximate size of timestamp and newline
            if (currentSize_ >= maxSize_) {
                rotateLog();
            }
            file.close();
        }
    }

private:
    void rotateLog() {
        std::string backup = filename_ + ".bak";
        std::rename(filename_.c_str(), backup.c_str());
        currentSize_ = 0;
    }

    std::string filename_;
    size_t maxSize_;
    size_t currentSize_;
};

int main() {
    Logger logger("application.log");
    logger.log("Application started");
    logger.log("Something happened");
    logger.log("Application stopped");

    return 0;
}