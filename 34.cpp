#include <iostream>
#include <string>
#include <dlfcn.h>

// Define the plugin interface
class PluginInterface {
public:
    virtual void execute() = 0;
};

// Function to load a plugin from a dynamic library
PluginInterface* loadPlugin(const std::string& libraryPath) {
    void* handle = dlopen(libraryPath.c_str(), RTLD_LAZY);
    if (!handle) {
        std::cerr << "Error loading library: " << dlerror() << std::endl;
        return nullptr;
    }

    // Get the plugin instance from the library
    PluginInterface* (*getInstance)() = (PluginInterface* (*)())dlsym(handle, "getInstance");
    if (!getInstance) {
        std::cerr << "Error getting plugin instance: " << dlerror() << std::endl;
        dlclose(handle);
        return nullptr;
    }

    return getInstance();
}

int main() {
    // Load plugins from dynamic libraries
    std::string plugin1Path = "./plugin1.so";
    std::string plugin2Path = "./plugin2.so";

    PluginInterface* plugin1 = loadPlugin(plugin1Path);
    PluginInterface* plugin2 = loadPlugin(plugin2Path);

    // Call the common interface function on each plugin
    if (plugin1) {
        plugin1->execute();
    }

    if (plugin2) {
        plugin2->execute();
    }

    // Clean up
    delete plugin1;
    delete plugin2;

    return 0;
}
#include <iostream>
#include "PluginInterface.h"

class Plugin1 : public PluginInterface {
public:
    void execute() override {
        std::cout << "Plugin 1 executing..." << std::endl;
    }
};

extern "C" PluginInterface* getInstance() {
    return new Plugin1();
}
#include <iostream>
#include "PluginInterface.h"

class Plugin2 : public PluginInterface {
public:
    void execute() override {
        std::cout << "Plugin 2 executing..." << std::endl;
    }
};

extern "C" PluginInterface* getInstance() {
    return new Plugin2();
}