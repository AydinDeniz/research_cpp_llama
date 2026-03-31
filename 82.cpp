#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <sys/sysinfo.h>
#include <sys/statvfs.h>
#include <curl/curl.h> // Requires libcurl library

// Function to get CPU usage
float getCPUUsage() {
    // Get the current CPU usage
    long double a[4], b[4];
    FILE* fp;
    fp = fopen("/proc/stat", "r");
    fscanf(fp, "%*s %Lf %Lf %Lf %Lf", &a[0], &a[1], &a[2], &a[3]);
    fclose(fp);
    sleep(1);
    fp = fopen("/proc/stat", "r");
    fscanf(fp, "%*s %Lf %Lf %Lf %Lf", &b[0], &b[1], &b[2], &b[3]);
    fclose(fp);
    return ((b[0] + b[1] + b[2]) - (a[0] + a[1] + a[2])) / ((b[0] + b[1] + b[2] + b[3]) - (a[0] + a[1] + a[2] + a[3])) * 100;
}

// Function to get RAM usage
float getRAMUsage() {
    // Get the current RAM usage
    struct sysinfo memInfo;
    sysinfo(&memInfo);
    return (memInfo.totalram - memInfo.freeram) / (float)memInfo.totalram * 100;
}

// Function to get disk usage
float getDiskUsage() {
    // Get the current disk usage
    struct statvfs stat;
    statvfs("/", &stat);
    return (stat.f_blocks - stat.f_bfree) / (float)stat.f_blocks * 100;
}

// Function to send statistics to the remote server
void sendStatistics(float cpuUsage, float ramUsage, float diskUsage) {
    // Create a JSON object to store the statistics
    std::string jsonData = "{\"cpu_usage\": " + std::to_string(cpuUsage) + ", \"ram_usage\": " + std::to_string(ramUsage) + ", \"disk_usage\": " + std::to_string(diskUsage) + "}";

    // Send the JSON data to the remote server using libcurl
    CURL* curl;
    CURLcode res;
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, "http://example.com/collect_statistics");
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, jsonData.c_str());
        res = curl_easy_perform(curl);
        if(res != CURLE_OK) {
            std::cerr << "Error sending statistics: " << curl_easy_strerror(res) << std::endl;
        }
        curl_easy_cleanup(curl);
    }
    curl_global_cleanup();
}

int main() {
    // Create a thread to periodically collect and send statistics
    std::thread collectThread([] {
        while (true) {
            // Collect CPU, RAM, and disk statistics
            float cpuUsage = getCPUUsage();
            float ramUsage = getRAMUsage();
            float diskUsage = getDiskUsage();

            // Send the statistics to the remote server
            sendStatistics(cpuUsage, ramUsage, diskUsage);

            // Sleep for 1 minute before collecting statistics again
            std::this_thread::sleep_for(std::chrono::minutes(1));
        }
    });

    // Wait for the collect thread to finish
    collectThread.join();

    return 0;
}