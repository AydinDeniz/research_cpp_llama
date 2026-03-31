#include <iostream>
#include <string>
#include <Magick++.h> // Requires ImageMagick library

// Function to apply blur filter
void applyBlur(Magick::Image& image, const double radius) {
    image.blur(radius);
}

// Function to apply sharpen filter
void applySharpen(Magick::Image& image, const double radius) {
    image.sharpen(radius);
}

// Function to apply grayscale filter
void applyGrayscale(Magick::Image& image) {
    image.quantizeColorSpace(Magick::GRAYColorspace);
    image.quantizeColors(256);
    image.quantize();
}

int main() {
    // Initialize ImageMagick
    Magick::InitializeMagick(NULL);

    // Load an image
    Magick::Image image("input.jpg");

    // Apply filters
    applyBlur(image, 5.0);
    applySharpen(image, 2.0);
    applyGrayscale(image);

    // Save the result
    image.write("output.jpg");

    return 0;
}