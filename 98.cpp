#include <iostream>
#include <string>
#include <fstream>
#include <zip.h>
#include <dirent.h>
#include <sys/stat.h>

// Function to recursively zip files
void zipFiles(zip* archive, const std::string& directory) {
    // Open the directory
    DIR* dir = opendir(directory.c_str());
    if (!dir) {
        std::cerr << "Error opening directory" << std::endl;
        return;
    }

    // Iterate over the files in the directory
    dirent* entry;
    while ((entry = readdir(dir))) {
        // Skip the current and parent directories
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        // Construct the full path of the file
        std::string filePath = directory + "/" + entry->d_name;

        // Check if the file is a directory
        struct stat statbuf;
        if (stat(filePath.c_str(), &statbuf) != 0) {
            std::cerr << "Error getting file status" << std::endl;
            continue;
        }

        if (S_ISDIR(statbuf.st_mode)) {
            // Recursively zip the files in the directory
            zipFiles(archive, filePath);
        } else {
            // Open the file
            std::ifstream file(filePath, std::ios::binary);
            if (!file.is_open()) {
                std::cerr << "Error opening file" << std::endl;
                continue;
            }

            // Add the file to the archive
            zip_source* source = zip_source_buffer(archive, NULL, 0, 0);
            if (!source) {
                std::cerr << "Error creating zip source" << std::endl;
                continue;
            }

            char buffer[1024];
            while (file.read(buffer, 1024)) {
                zip_source_write(source, buffer, file.gcount());
            }
            zip_source_close(source);

            if (zip_add(archive, entry->d_name, source) < 0) {
                std::cerr << "Error adding file to archive" << std::endl;
            }
        }
    }

    // Close the directory
    closedir(dir);
}

int main() {
    // Get the directory path from the user
    std::string directory;
    std::cout << "Enter the directory path: ";
    std::cin >> directory;

    // Create a zip archive
    zip* archive = zip_open("archive.zip", ZIP_CREATE | ZIP_EXCL, NULL);
    if (!archive) {
        std::cerr << "Error creating zip archive" << std::endl;
        return 1;
    }

    // Recursively zip the files in the directory
    zipFiles(archive, directory);

    // Close the zip archive
    zip_close(archive);

    return 0;
}