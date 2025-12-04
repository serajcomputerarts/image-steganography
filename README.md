# 👁️‍🗨️ Image Steganography Tool

<div align="center">

![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Windows](https://img.shields.io/badge/Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-green.svg?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Active-success?style=for-the-badge)

** C++ implementation of LSB steganography for hiding secret messages within images**

[Features](#-features) • [Installation](#-installation) • [Usage](#-usage) • [Examples](#-examples) • [Documentation](#-documentation)

</div>

---

## 📸 Screenshots

<div align="center">

### Hiding a Secret Message
<img src="screenshots/hide.jpg" alt="Hide Message" width="400">

### Extracting Hidden Message
<img src="screenshots/extract.jpg" alt="extract Message" width="400">

</div>

---

## ✨ Features

- 🔐 **Secure Hiding**: Uses LSB (Least Significant Bit) technique to embed messages in image pixels
- 🖼️ **Multi-Format Support**: Reads JPG, PNG, BMP, and other common image formats
- 💾 **Lossless Output**: Automatically converts to PNG format to preserve hidden data
- 📊 **Capacity Check**: Calculates and displays maximum message capacity before encoding
- ⚡ **Fast Performance**: Efficient bit manipulation for quick encoding/decoding
- 🛡️ **Data Protection**: Prevents data loss by warning about lossy compression formats
- 🎯 **Simple CLI**: Easy-to-use command-line interface
- 🔄 **Auto Conversion**: Automatically converts JPEG output to PNG

---

## 🚀 Quick Start

### Prerequisites

- **Compiler**: MinGW-w64 (GCC 6.3.0 or later)
- **OS**: Windows 7 or later
- **Standard**: C++11

### Installation

**Clone the repository:**
```bash
git clone https://github.com/serajcomputerarts/image-steganography.git
cd image-steganography
compile.bat
stego.exe hide <input_image> <output_image> "Your secret message"
stego.exe extract <image_with_hidden_message>
```

