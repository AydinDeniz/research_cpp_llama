#ifndef PLUGIN_H
#define PLUGIN_H

// Define the plugin interface
class Plugin {
public:
    virtual void init() = 0;
    virtual void run() = 0;
    virtual void cleanup() = 0;
};

// Define the plugin export function
extern "C" Plugin* createPlugin();

#endif // PLUGIN_H
#include "plugin.h"

// Define the plugin implementation
class MyPlugin : public Plugin {
public:
    void init() override {
        std::cout << "MyPlugin initialized" << std::endl;
    }

    void run() override {
        std::cout << "MyPlugin running" << std::endl;
    }

    void cleanup() override {
        std::cout << "MyPlugin cleaned up" << std::endl;
    }
};

// Define the plugin export function
extern "C" Plugin* createPlugin() {
    return new MyPlugin();
}
#include <iostream>
#include <dlfcn.h> // Linux
#include <windows.h> // Windows

// Define the plugin loader function
Plugin* loadPlugin(const std::string& pluginName) {
    // Linux
    void* handle = dlopen(pluginName.c_str(), RTLD_LAZY);
    if (!handle) {
        std::cerr << "Error loading plugin: " << dlerror() << std::endl;
        return nullptr;
    }

    // Get the plugin export function
    Plugin* (*createPlugin)() = (Plugin* (*)())dlsym(handle, "createPlugin");
    if (!createPlugin) {
        std::cerr << "Error getting plugin export function" << std::endl;
        dlclose(handle);
        return nullptr;
    }

    // Create the plugin instance
    Plugin* plugin = createPlugin();
    if (!plugin) {
        std::cerr << "Error creating plugin instance" << std::endl;
        dlclose(handle);
        return nullptr;
    }

    // Return the plugin instance
    return plugin;
}

// Define the plugin unloader function
void unloadPlugin(Plugin* plugin) {
    // Linux
    dlclose(plugin);
}

int main() {
    // Load the plugin
    Plugin* plugin = loadPlugin("./myplugin.so"); // Linux
    // Plugin* plugin = loadPlugin("myplugin.dll"); // Windows

    if (plugin) {
        // Initialize the plugin
        plugin->init();

        // Run the plugin
        plugin->run();

        // Clean up the plugin
        plugin->cleanup();

        // Unload the plugin
        unloadPlugin(plugin);
    }

    return 0;
}