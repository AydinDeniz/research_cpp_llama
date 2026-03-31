#include <iostream>
#include <fstream>
#include <cstdint>

struct Pixel {
    uint8_t r, g, b;
};

Pixel* loadImage(const char* filename, int& width, int& height) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return nullptr;
    }

    // Read image dimensions (assuming 24-bit BMP format)
    file.seekg(18);
    file.read(reinterpret_cast<char*>(&width), 4);
    file.read(reinterpret_cast<char*>(&height), 4);

    // Allocate memory for pixel data
    Pixel* pixels = new Pixel[width * height];

    // Read pixel data (assuming 24-bit BMP format)
    file.seekg(54);
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            file.read(reinterpret_cast<char*>(&pixels[i * width + j].b), 1);
            file.read(reinterpret_cast<char*>(&pixels[i * width + j].g), 1);
            file.read(reinterpret_cast<char*>(&pixels[i * width + j].r), 1);
        }
    }

    file.close();
    return pixels;
}

uint8_t* convertToGrayscale(Pixel* pixels, int width, int height) {
    uint8_t* grayscalePixels = new uint8_t[width * height];

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            Pixel pixel = pixels[i * width + j];
            uint8_t grayscaleValue = (pixel.r * 0.2126 + pixel.g * 0.7152 + pixel.b * 0.0722);
            grayscalePixels[i * width + j] = grayscaleValue;
        }
    }

    delete[] pixels;
    return grayscalePixels;
}

int main() {
    int width, height;
    Pixel* pixels = loadImage("image.bmp", width, height);
    if (pixels == nullptr) {
        return 1;
    }

    uint8_t* grayscalePixels = convertToGrayscale(pixels, width, height);

    // Use grayscalePixels array as needed

    delete[] grayscalePixels;
    return 0;
}