#include <iostream>
#include <string>
#include <dlfcn.h>

// Function to handle errors
void handleError(const std::string& message) {
    std::cerr << "Error: " << message << std::endl;
    exit(1);
}

// Class to represent a dynamic module
class DynamicModule {
public:
    // Constructor
    DynamicModule(const std::string& filename) {
        handle_ = dlopen(filename.c_str(), RTLD_LAZY);
        if (handle_ == nullptr) {
            handleError("Failed to open module");
        }
    }

    // Destructor
    ~DynamicModule() {
        if (dlclose(handle_) != 0) {
            handleError("Failed to close module");
        }
    }

    // Function to retrieve a symbol from the module
    void* getSymbol(const std::string& symbolName) {
        void* symbol = dlsym(handle_, symbolName.c_str());
        if (symbol == nullptr) {
            handleError("Failed to retrieve symbol");
        }
        return symbol;
    }

private:
    void* handle_;
};

// Function to execute an exported function from a module
void executeFunction(DynamicModule& module, const std::string& functionName) {
    void* function = module.getSymbol(functionName);
    if (function == nullptr) {
        handleError("Failed to retrieve function");
    }

    // Cast the function to the correct type and call it
    typedef void (*func_t)();
    func_t func = reinterpret_cast<func_t>(function);
    func();
}

int main() {
    std::string filename = "./my_plugin.so";
    DynamicModule module(filename);

    std::string functionName = "my_function";
    executeFunction(module, functionName);

    return 0;
}