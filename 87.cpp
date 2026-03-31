#include <iostream>
#include <string>
#include <curl/curl.h>
#include <json/json.h>

// Function to perform a GET request
std::string performGetRequest(const std::string& url) {
    CURL* curl;
    CURLcode res;
    std::string readBuffer;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, [](void* contents, size_t size, size_t nmemb, void* userp) {
            ((std::string*)userp)->append((char*)contents, size * nmemb);
            return size * nmemb;
        });
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            std::cerr << "cURL error: " << curl_easy_strerror(res) << std::endl;
        }
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();

    return readBuffer;
}

// Function to perform a POST request
std::string performPostRequest(const std::string& url, const std::string& data) {
    CURL* curl;
    CURLcode res;
    std::string readBuffer;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, [](void* contents, size_t size, size_t nmemb, void* userp) {
            ((std::string*)userp)->append((char*)contents, size * nmemb);
            return size * nmemb;
        });
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data.c_str());
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            std::cerr << "cURL error: " << curl_easy_strerror(res) << std::endl;
        }
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();

    return readBuffer;
}

// Function to parse JSON response
Json::Value parseJsonResponse(const std::string& response) {
    Json::Value jsonData;
    Json::Reader jsonReader;

    if (!jsonReader.parse(response, jsonData)) {
        std::cerr << "Error parsing JSON response" << std::endl;
    }

    return jsonData;
}

// Function to print formatted output to the terminal
void printFormattedOutput(const Json::Value& jsonData) {
    std::cout << "Formatted Output:" << std::endl;
    for (const auto& key : jsonData.getMemberNames()) {
        std::cout << key << ": " << jsonData[key].asString() << std::endl;
    }
}

int main() {
    // Perform a GET request
    std::string url = "https://jsonplaceholder.typicode.com/todos/1";
    std::string response = performGetRequest(url);
    Json::Value jsonData = parseJsonResponse(response);
    printFormattedOutput(jsonData);

    // Perform a POST request
    url = "https://jsonplaceholder.typicode.com/posts";
    std::string data = "{\"title\":\"foo\",\"body\":\"bar\",\"userId\":1}";
    response = performPostRequest(url, data);
    jsonData = parseJsonResponse(response);
    printFormattedOutput(jsonData);

    return 0;
}