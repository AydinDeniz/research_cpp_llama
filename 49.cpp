#include <iostream>
#include <string>
#include <Windows.h>
#include <TlHelp32.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Function to get the process ID of a process by name
DWORD getProcessId(const std::string& processName) {
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) {
        handleError("Failed to create snapshot");
    }

    PROCESSENTRY32 pe;
    pe.dwSize = sizeof(PROCESSENTRY32);
    if (!Process32First(hSnapshot, &pe)) {
        handleError("Failed to get first process");
    }

    DWORD processId = 0;
    do {
        if (std::string(pe.szExeFile) == processName) {
            processId = pe.th32ProcessID;
            break;
        }
    } while (Process32Next(hSnapshot, &pe));

    CloseHandle(hSnapshot);
    return processId;
}

// Function to read data from a process's memory
void readData(HANDLE hProcess, LPVOID address, LPVOID buffer, SIZE_T size) {
    if (!ReadProcessMemory(hProcess, address, buffer, size, nullptr)) {
        handleError("Failed to read process memory");
    }
}

int main() {
    std::string processName = "my_simulation.exe";
    DWORD processId = getProcessId(processName);
    if (processId == 0) {
        handleError("Failed to get process ID");
    }

    HANDLE hProcess = OpenProcess(PROCESS_VM_READ, FALSE, processId);
    if (hProcess == nullptr) {
        handleError("Failed to open process");
    }

    LPVOID address = (LPVOID)0x10000000; // Replace with the address of the data you want to read
    LPVOID buffer = new char[1024]; // Replace with the size of the data you want to read
    SIZE_T size = 1024;

    readData(hProcess, address, buffer, size);

    std::cout << "Data: " << (char*)buffer << std::endl;

    delete[] buffer;
    CloseHandle(hProcess);

    return 0;
}
// my_simulation.cpp
#include <iostream>
#include <string>

int main() {
    std::string data = "Hello from simulation!";
    // Replace with the address of the data you want to read
    LPVOID address = (LPVOID)0x10000000;
    // Replace with the size of the data you want to read
    SIZE_T size = 1024;

    // Simulate some work
    std::cout << "Simulation started..." << std::endl;
    Sleep(10000);
    std::cout << "Simulation finished." << std::endl;

    return 0;
}