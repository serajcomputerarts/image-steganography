#ifndef IMAGE_STEGANOGRAPHY_H
#define IMAGE_STEGANOGRAPHY_H

#include <string>
#include <vector>

class ImageSteganography {
private:
    unsigned char* imageData;
    int width;
    int height;
    int channels;
    std::string imagePath;

    static constexpr int MESSAGE_LENGTH_BITS = 32;
    static constexpr int BITS_PER_BYTE = 8;

    void charToBits(char c, bool bits[8]) const;
    char bitsToChar(const bool bits[8]) const;
    int calculateMaxCapacity() const;
    void embedBit(unsigned char& pixel, bool bit) const;
    bool extractBit(unsigned char pixel) const;

public:
    explicit ImageSteganography(const std::string& path);
    ~ImageSteganography();

    ImageSteganography(const ImageSteganography&) = delete;
    ImageSteganography& operator=(const ImageSteganography&) = delete;

    bool hideMessage(const std::string& message, const std::string& outputPath);
    std::string extractMessage() const;
    void displayInfo() const;

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    int getChannels() const { return channels; }
    int getMaxCapacity() const { return calculateMaxCapacity(); }
};

#endif
