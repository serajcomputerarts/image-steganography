#include "ImageSteganography.h"
#include <iostream>
#include <stdexcept>
#include <algorithm>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

ImageSteganography::ImageSteganography(const std::string& path) 
    : imagePath(path), imageData(nullptr), width(0), height(0), channels(0) {
    imageData = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if (!imageData) {
        throw std::runtime_error("Failed to load image: " + path);
    }
}

ImageSteganography::~ImageSteganography() {
    if (imageData) {
        stbi_image_free(imageData);
    }
}

void ImageSteganography::charToBits(char c, bool bits[8]) const {
    for (int i = 0; i < BITS_PER_BYTE; i++) {
        bits[7 - i] = (c >> i) & 1;
    }
}

char ImageSteganography::bitsToChar(const bool bits[8]) const {
    char c = 0;
    for (int i = 0; i < BITS_PER_BYTE; i++) {
        c |= (bits[7 - i] << i);
    }
    return c;
}

int ImageSteganography::calculateMaxCapacity() const {
    return (width * height * channels) / BITS_PER_BYTE - 4;
}

void ImageSteganography::embedBit(unsigned char& pixel, bool bit) const {
    pixel = (pixel & 0xFE) | bit;
}

bool ImageSteganography::extractBit(unsigned char pixel) const {
    return pixel & 1;
}

// Helper function to get file extension
std::string getFileExtension(const std::string& path) {
    size_t dotPos = path.find_last_of(".");
    if (dotPos != std::string::npos) {
        std::string ext = path.substr(dotPos + 1);
        std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
        return ext;
    }
    return "";
}

// Helper function to change extension to PNG
std::string changeToPNG(const std::string& path) {
    size_t dotPos = path.find_last_of(".");
    if (dotPos != std::string::npos) {
        return path.substr(0, dotPos) + ".png";
    }
    return path + ".png";
}

bool ImageSteganography::hideMessage(const std::string& message, const std::string& outputPath) {
    int maxCapacity = calculateMaxCapacity();
    
    if (static_cast<int>(message.length()) > maxCapacity) {
        std::cerr << "Error: Message too long!" << std::endl;
        std::cerr << "Max capacity: " << maxCapacity << " characters" << std::endl;
        std::cerr << "Message length: " << message.length() << " characters" << std::endl;
        return false;
    }

    size_t totalPixels = width * height * channels;
    std::vector<unsigned char> newImageData(imageData, imageData + totalPixels);

    int messageLength = message.length();
    
    // Embed message length in first 32 bits
    for (int i = 0; i < MESSAGE_LENGTH_BITS; i++) {
        bool bit = (messageLength >> (MESSAGE_LENGTH_BITS - 1 - i)) & 1;
        embedBit(newImageData[i], bit);
    }

    // Embed message
    int bitIndex = MESSAGE_LENGTH_BITS;
    for (char c : message) {
        bool bits[BITS_PER_BYTE];
        charToBits(c, bits);
        
        for (int i = 0; i < BITS_PER_BYTE; i++) {
            embedBit(newImageData[bitIndex++], bits[i]);
        }
    }

    // Check output format and auto-convert to PNG if needed
    std::string finalOutputPath = outputPath;
    std::string outputExt = getFileExtension(outputPath);
    
    if (outputExt == "jpg" || outputExt == "jpeg") {
        finalOutputPath = changeToPNG(outputPath);
        std::cout << "\n*** WARNING: JPEG format will corrupt hidden data! ***" << std::endl;
        std::cout << "Automatically converting output to PNG format..." << std::endl;
        std::cout << "New output file: " << finalOutputPath << std::endl << std::endl;
    }

    // Always save as PNG to preserve LSB bits
    int result = stbi_write_png(finalOutputPath.c_str(), width, height, channels, 
                                 newImageData.data(), width * channels);
    
    if (result) {
        std::cout << "Success: Message hidden in " << finalOutputPath << std::endl;
        std::cout << "Message length: " << messageLength << " characters" << std::endl;
        std::cout << "Output format: PNG (lossless)" << std::endl;
        return true;
    }
    
    std::cerr << "Error: Failed to save image" << std::endl;
    return false;
}

std::string ImageSteganography::extractMessage() const {
    // Check if input is JPEG
    std::string inputExt = getFileExtension(imagePath);
    if (inputExt == "jpg" || inputExt == "jpeg") {
        std::cout << "\n*** WARNING: This is a JPEG file! ***" << std::endl;
        std::cout << "JPEG compression may have destroyed the hidden message." << std::endl;
        std::cout << "For reliable extraction, the image must be in PNG format." << std::endl;
        std::cout << "Attempting extraction anyway...\n" << std::endl;
    }

    int messageLength = 0;
    for (int i = 0; i < MESSAGE_LENGTH_BITS; i++) {
        bool bit = extractBit(imageData[i]);
        messageLength |= (bit << (MESSAGE_LENGTH_BITS - 1 - i));
    }

    int maxCapacity = calculateMaxCapacity();
    if (messageLength <= 0 || messageLength > maxCapacity) {
        std::cerr << "Error: Invalid message length or corrupted image" << std::endl;
        std::cerr << "Detected length: " << messageLength << " (max: " << maxCapacity << ")" << std::endl;
        
        if (inputExt == "jpg" || inputExt == "jpeg") {
            std::cerr << "\nLikely cause: JPEG compression destroyed the hidden data." << std::endl;
            std::cerr << "Solution: Use PNG format for images with hidden messages." << std::endl;
        }
        
        return "";
    }

    std::string message;
    message.reserve(messageLength);
    
    int bitIndex = MESSAGE_LENGTH_BITS;
    for (int i = 0; i < messageLength; i++) {
        bool bits[BITS_PER_BYTE];
        for (int j = 0; j < BITS_PER_BYTE; j++) {
            bits[j] = extractBit(imageData[bitIndex++]);
        }
        message += bitsToChar(bits);
    }

    std::cout << "Success: Message extracted (" << messageLength << " characters)" << std::endl;
    return message;
}

void ImageSteganography::displayInfo() const {
    std::cout << "\n========================================" << std::endl;
    std::cout << "Image Information:" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "Path: " << imagePath << std::endl;
    
    std::string ext = getFileExtension(imagePath);
    std::cout << "Format: " << ext << std::endl;
    
    std::cout << "Dimensions: " << width << " x " << height << std::endl;
    std::cout << "Channels: " << channels << std::endl;
    std::cout << "Max capacity: " << calculateMaxCapacity() << " characters" << std::endl;
    
    if (ext == "jpg" || ext == "jpeg") {
        std::cout << "\n*** FORMAT WARNING ***" << std::endl;
        std::cout << "JPEG uses lossy compression!" << std::endl;
        std::cout << "Hidden messages will be corrupted." << std::endl;
        std::cout << "Recommendation: Convert to PNG first." << std::endl;
    } else if (ext == "png") {
        std::cout << "\nFormat: PNG (lossless) - Perfect for steganography!" << std::endl;
    }
    
    std::cout << "========================================\n" << std::endl;
}