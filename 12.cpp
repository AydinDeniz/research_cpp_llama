#include <iostream>
#include <string>
#include <curl/curl.h>
#include <json/json.h>

size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

void printJsonResponse(const std::string& url) {
    CURL* curl;
    CURLcode res;
    std::string readBuffer;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            std::cerr << "cURL error: " << curl_easy_strerror(res) << std::endl;
        }
        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();

    Json::Value jsonData;
    Json::Reader jsonReader;

    if (jsonReader.parse(readBuffer, jsonData)) {
        std::cout << jsonData << std::endl;
    } else {
        std::cerr << "Error parsing JSON" << std::endl;
    }
}

int main() {
    std::string url = "https://jsonplaceholder.typicode.com/todos/1";
    printJsonResponse(url);
    return 0;
}