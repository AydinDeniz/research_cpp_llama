#include <iostream>
#include <string>
#include <cstring>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <semaphore.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Class to manage shared memory
class SharedMemoryManager {
public:
    // Constructor
    SharedMemoryManager(const std::string& shmName, std::size_t shmSize) {
        shmFd_ = shm_open(shmName.c_str(), O_RDWR | O_CREAT, 0666);
        if (shmFd_ == -1) {
            handleError("Failed to open shared memory");
        }

        if (ftruncate(shmFd_, shmSize) == -1) {
            handleError("Failed to set shared memory size");
        }

        shmPtr_ = mmap(nullptr, shmSize, PROT_READ | PROT_WRITE, MAP_SHARED, shmFd_, 0);
        if (shmPtr_ == MAP_FAILED) {
            handleError("Failed to map shared memory");
        }

        sem_ = sem_open((shmName + "_sem").c_str(), O_RDWR | O_CREAT, 0666, 1);
        if (sem_ == SEM_FAILED) {
            handleError("Failed to open semaphore");
        }
    }

    // Destructor
    ~SharedMemoryManager() {
        if (munmap(shmPtr_, shmSize_) == -1) {
            handleError("Failed to unmap shared memory");
        }

        if (close(shmFd_) == -1) {
            handleError("Failed to close shared memory file descriptor");
        }

        if (shm_unlink(shmName_.c_str()) == -1) {
            handleError("Failed to unlink shared memory");
        }

        if (sem_close(sem_) == -1) {
            handleError("Failed to close semaphore");
        }

        if (sem_unlink((shmName_ + "_sem").c_str()) == -1) {
            handleError("Failed to unlink semaphore");
        }
    }

    // Function to write to shared memory
    void write(const std::string& data) {
        if (sem_wait(sem_) == -1) {
            handleError("Failed to wait on semaphore");
        }

        std::memcpy(shmPtr_, data.c_str(), data.length());

        if (sem_post(sem_) == -1) {
            handleError("Failed to post semaphore");
        }
    }

    // Function to read from shared memory
    std::string read() {
        if (sem_wait(sem_) == -1) {
            handleError("Failed to wait on semaphore");
        }

        std::string data(shmPtr_);

        if (sem_post(sem_) == -1) {
            handleError("Failed to post semaphore");
        }

        return data;
    }

private:
    int shmFd_;
    void* shmPtr_;
    sem_t* sem_;
    std::string shmName_;
    std::size_t shmSize_;
};

int main() {
    std::string shmName = "/my_shm";
    std::size_t shmSize = 1024;

    SharedMemoryManager shmManager(shmName, shmSize);

    // Write to shared memory
    std::string data = "Hello, World!";
    shmManager.write(data);

    // Read from shared memory
    std::string readData = shmManager.read();
    std::cout << "Read from shared memory: " << readData << std::endl;

    return 0;
}