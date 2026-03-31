#include <iostream>
#include <fstream>
#include <json/json.h> // Requires jsoncpp library
#include <curl/curl.h> // Requires libcurl library

// Function to load configuration data from a local JSON file
Json::Value loadLocalConfig(const std::string& filename) {
    Json::Value config;
    std::ifstream file(filename);
    if (file.is_open()) {
        file >> config;
    } else {
        std::cerr << "Error opening local configuration file." << std::endl;
    }
    return config;
}

// Function to load configuration data from a remote REST API
Json::Value loadRemoteConfig(const std::string& url) {
    Json::Value config;
    CURL* curl;
    CURLcode res;
    std::string readBuffer;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, [](void *data, size_t size, size_t nmemb, void *userp) {
            std::string& buffer = *reinterpret_cast<std::string*>(userp);
            buffer.assign(data, size * nmemb);
            return size * nmemb;
        });
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);

        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            std::cerr << "Error loading remote configuration: " << curl_easy_strerror(res) << std::endl;
        } else {
            Json::Reader reader;
            reader.parse(readBuffer, config);
        }

        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();

    return config;
}

// Function to merge two configuration objects
Json::Value mergeConfigs(const Json::Value& localConfig, const Json::Value& remoteConfig) {
    Json::Value mergedConfig = localConfig;

    for (const auto& key : remoteConfig.getMemberNames()) {
        if (mergedConfig.isMember(key)) {
            if (mergedConfig[key].isObject() && remoteConfig[key].isObject()) {
                mergedConfig[key] = mergeConfigs(mergedConfig[key], remoteConfig[key]);
            } else {
                mergedConfig[key] = remoteConfig[key];
            }
        } else {
            mergedConfig[key] = remoteConfig[key];
        }
    }

    return mergedConfig;
}

int main() {
    // Load local configuration data
    Json::Value localConfig = loadLocalConfig("local_config.json");

    // Load remote configuration data
    Json::Value remoteConfig = loadRemoteConfig("https://example.com/remote_config.json");

    // Merge configuration data
    Json::Value mergedConfig = mergeConfigs(localConfig, remoteConfig);

    // Print merged configuration data
    std::cout << mergedConfig << std::endl;

    return 0;
}