#include <iostream>
#include <fstream>
#include <string>
#include <zlib.h>

// Function to compress a file
void compressFile(const std::string& inputFilename, const std::string& outputFilename) {
    // Open input file
    std::ifstream inputFile(inputFilename, std::ios_base::binary);
    if (!inputFile.is_open()) {
        std::cerr << "Error opening input file." << std::endl;
        return;
    }

    // Open output file
    std::ofstream outputFile(outputFilename, std::ios_base::binary);
    if (!outputFile.is_open()) {
        std::cerr << "Error opening output file." << std::endl;
        inputFile.close();
        return;
    }

    // Initialize zlib stream
    z_stream strm;
    strm.zalloc = Z_NULL;
    strm.zfree = Z_NULL;
    strm.opaque = Z_NULL;

    // Initialize compression
    deflateInit(&strm, Z_DEFAULT_COMPRESSION);

    // Compress data
    char inBuffer[1024];
    char outBuffer[1024];
    do {
        // Read input data
        inputFile.read(inBuffer, 1024);
        strm.avail_in = inputFile.gcount();
        strm.next_in = (Bytef*)inBuffer;

        // Compress data
        do {
            strm.avail_out = 1024;
            strm.next_out = (Bytef*)outBuffer;
            deflate(&strm, Z_NO_FLUSH);
            outputFile.write(outBuffer, 1024 - strm.avail_out);
        } while (strm.avail_out == 0);
    } while (strm.avail_in != 0);

    // Finish compression
    deflate(&strm, Z_FINISH);
    outputFile.write(outBuffer, 1024 - strm.avail_out);

    // Clean up
    deflateEnd(&strm);
    inputFile.close();
    outputFile.close();
}

// Function to decompress a file
void decompressFile(const std::string& inputFilename, const std::string& outputFilename) {
    // Open input file
    std::ifstream inputFile(inputFilename, std::ios_base::binary);
    if (!inputFile.is_open()) {
        std::cerr << "Error opening input file." << std::endl;
        return;
    }

    // Open output file
    std::ofstream outputFile(outputFilename, std::ios_base::binary);
    if (!outputFile.is_open()) {
        std::cerr << "Error opening output file." << std::endl;
        inputFile.close();
        return;
    }

    // Initialize zlib stream
    z_stream strm;
    strm.zalloc = Z_NULL;
    strm.zfree = Z_NULL;
    strm.opaque = Z_NULL;

    // Initialize decompression
    inflateInit(&strm);

    // Decompress data
    char inBuffer[1024];
    char outBuffer[1024];
    do {
        // Read input data
        inputFile.read(inBuffer, 1024);
        strm.avail_in = inputFile.gcount();
        strm.next_in = (Bytef*)inBuffer;

        // Decompress data
        do {
            strm.avail_out = 1024;
            strm.next_out = (Bytef*)outBuffer;
            inflate(&strm, Z_NO_FLUSH);
            outputFile.write(outBuffer, 1024 - strm.avail_out);
        } while (strm.avail_out == 0);
    } while (strm.avail_in != 0);

    // Finish decompression
    inflate(&strm, Z_FINISH);
    outputFile.write(outBuffer, 1024 - strm.avail_out);

    // Clean up
    inflateEnd(&strm);
    inputFile.close();
    outputFile.close();
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <input_file> <output_file> <compress/decompress>" << std::endl;
        return 1;
    }

    std::string inputFilename = argv[1];
    std::string outputFilename = argv[2];
    std::string operation = argv[3];

    if (operation == "compress") {
        compressFile(inputFilename, outputFilename);
    } else if (operation == "decompress") {
        decompressFile(inputFilename, outputFilename);
    } else {
        std::cerr << "Invalid operation." << std::endl;
        return 1;
    }

    return 0;
}