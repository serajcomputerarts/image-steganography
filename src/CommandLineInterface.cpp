#include "CommandLineInterface.h"
#include "ImageSteganography.h"
#include <iostream>
#include <stdexcept>

void CommandLineInterface::printUsage() {
    std::cout << "\n=====================================================" << std::endl;
    std::cout << "     Image Steganography Tool - LSB Method" << std::endl;
    std::cout << "=====================================================" << std::endl;
    std::cout << "\nUsage:" << std::endl;
    std::cout << "  Hide message:" << std::endl;
    std::cout << "    stego.exe hide <input> <output> \"message\"" << std::endl;
    std::cout << "\n  Extract message:" << std::endl;
    std::cout << "    stego.exe extract <image>" << std::endl;
    std::cout << "\n  Display info:" << std::endl;
    std::cout << "    stego.exe info <image>" << std::endl;
    std::cout << "\nExamples:" << std::endl;
    std::cout << "  stego.exe hide photo.jpg secret.jpg \"Secret message\"" << std::endl;
    std::cout << "  stego.exe extract secret.png" << std::endl;
    std::cout << "  stego.exe info photo.jpg" << std::endl;
    std::cout << "\nIMPORTANT NOTES:" << std::endl;
    std::cout << "  - Input: Can be JPG, PNG, BMP, etc." << std::endl;
    std::cout << "  - Output: Automatically saved as PNG" << std::endl;
    std::cout << "  - JPG output will be converted to PNG automatically" << std::endl;
    std::cout << "  - Only PNG files preserve hidden messages correctly" << std::endl;
    std::cout << "\n=====================================================" << std::endl;
}

void CommandLineInterface::handleHideCommand(int argc, char* argv[]) {
    if (argc != 5) {
        throw std::invalid_argument("Invalid number of arguments for hide command");
    }

    std::string inputPath = argv[2];
    std::string outputPath = argv[3];
    std::string message = argv[4];

    ImageSteganography stego(inputPath);
    stego.displayInfo();
    
    if (stego.hideMessage(message, outputPath)) {
        std::cout << "\nOperation completed successfully!" << std::endl;
    }
}

void CommandLineInterface::handleExtractCommand(int argc, char* argv[]) {
    if (argc != 3) {
        throw std::invalid_argument("Invalid number of arguments for extract command");
    }

    std::string imagePath = argv[2];
    ImageSteganography stego(imagePath);
    std::string message = stego.extractMessage();
    
    if (!message.empty()) {
        std::cout << "\n========================================" << std::endl;
        std::cout << "Extracted Message:" << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << message << std::endl;
        std::cout << "========================================\n" << std::endl;
    }
}

void CommandLineInterface::handleInfoCommand(int argc, char* argv[]) {
    if (argc != 3) {
        throw std::invalid_argument("Invalid number of arguments for info command");
    }

    std::string imagePath = argv[2];
    ImageSteganography stego(imagePath);
    stego.displayInfo();
}

int CommandLineInterface::run(int argc, char* argv[]) {
    if (argc < 3) {
        printUsage();
        return 1;
    }

    std::string command = argv[1];

    try {
        if (command == "hide") {
            handleHideCommand(argc, argv);
        } else if (command == "extract") {
            handleExtractCommand(argc, argv);
        } else if (command == "info") {
            handleInfoCommand(argc, argv);
        } else {
            std::cerr << "Error: Unknown command '" << command << "'" << std::endl;
            printUsage();
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}