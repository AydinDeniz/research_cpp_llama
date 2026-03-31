#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <curl/curl.h>

// Structure to hold download information
struct DownloadInfo {
    std::string url;
    std::string filename;
    size_t totalSize;
    size_t downloadedSize;
    bool resume;
};

// Function to write data to file
static size_t writeData(void* ptr, size_t size, size_t nmemb, void* data) {
    DownloadInfo* downloadInfo = static_cast<DownloadInfo*>(data);
    std::ofstream file(downloadInfo->filename, std::ios::binary | std::ios::app);

    if (!file.is_open()) {
        std::cerr << "Error opening file for writing." << std::endl;
        return 0;
    }

    file.write(static_cast<char*>(ptr), size * nmemb);
    downloadInfo->downloadedSize += size * nmemb;

    // Show progress
    std::cout << "\rDownloaded " << downloadInfo->downloadedSize << " bytes out of " << downloadInfo->totalSize << " bytes.";
    std::cout.flush();

    return size * nmemb;
}

// Function to download file in a separate thread
void downloadFile(DownloadInfo* downloadInfo) {
    CURL* curl;
    CURLcode res;

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        // Set URL and write function
        curl_easy_setopt(curl, CURLOPT_URL, downloadInfo->url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeData);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, downloadInfo);

        // Resume partial download if necessary
        if (downloadInfo->resume) {
            std::ifstream file(downloadInfo->filename, std::ios::binary | std::ios::ate);
            if (file.is_open()) {
                downloadInfo->downloadedSize = file.tellg();
                file.close();

                std::string range = "bytes=" + std::to_string(downloadInfo->downloadedSize) + "-";
                curl_easy_setopt(curl, CURLOPT_RANGE, range.c_str());
            }
        }

        // Get file size
        curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            std::cerr << "Error getting file size: " << curl_easy_strerror(res) << std::endl;
            return;
        }

        double fileSize;
        res = curl_easy_getinfo(curl, CURLINFO_CONTENT_LENGTH_DOWNLOAD, &fileSize);
        if(res != CURLE_OK) {
            std::cerr << "Error getting file size: " << curl_easy_strerror(res) << std::endl;
            return;
        }

        downloadInfo->totalSize = static_cast<size_t>(fileSize);

        // Download file
        curl_easy_setopt(curl, CURLOPT_NOBODY, 0L);
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            std::cerr << "Error downloading file: " << curl_easy_strerror(res) << std::endl;
            return;
        }

        curl_easy_cleanup(curl);
    }

    curl_global_cleanup();
}

int main() {
    DownloadInfo downloadInfo;
    downloadInfo.url = "http://example.com/file.txt";
    downloadInfo.filename = "file.txt";
    downloadInfo.resume = true;

    std::thread downloadThread(downloadFile, &downloadInfo);
    downloadThread.join();

    std::cout << std::endl;

    return 0;
}