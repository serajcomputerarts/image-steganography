# Image Steganography Tool

A C++ implementation of LSB steganography for hiding messages in JPEG images.

## Requirements

- MinGW-w64 (g++)
- Windows 7 or later

## Building

Simply run:
```cmd
compile.bat
```

## Usage

### Hide a message
```cmd
stego.exe hide input.jpg output.jpg "Your secret message"
```

### Extract a message
```cmd
stego.exe extract output.jpg
```

### Display image info
```cmd
stego.exe info input.jpg
```

## License

MIT License
