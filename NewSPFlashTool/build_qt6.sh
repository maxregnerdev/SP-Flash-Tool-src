#!/bin/bash

# MaxRegner Flash Tool - Qt6 Build Script for Linux amd64
# This script builds the project with Qt6

set -e

echo "=========================================="
echo "MaxRegner Flash Tool - Qt6 Build Script"
echo "=========================================="

# Check if running as root
if [ "$(id -u)" -eq 0 ]; then
    echo "WARNING: Running as root is not recommended!"
    read -p "Continue anyway? [y/N] " -n 1 -r
    echo
    if [[ ! $REPLY =~ ^[Yy]$ ]]; then
        exit 1
    fi
fi

# Detect system
UNAME=$(uname -m)
if [ "$UNAME" != "x86_64" ]; then
    echo "ERROR: This script is for x86_64 (amd64) only!"
    exit 1
fi

# Check for Qt6
QT6_FOUND=0
if command -v qmake6 &> /dev/null; then
    QT6_FOUND=1
    QMAKE="qmake6"
    echo "✓ Qt6 found (qmake6)"
elif command -v qmake &> /dev/null; then
    # Check if qmake is Qt6
    QMAKE_VERSION=$(qmake -version 2>&1 | head -1)
    if [[ $QMAKE_VERSION == *"6."* ]]; then
        QT6_FOUND=1
        QMAKE="qmake"
        echo "✓ Qt6 found (qmake)"
    fi
fi

if [ $QT6_FOUND -eq 0 ]; then
    echo "ERROR: Qt6 not found!"
    echo "Please install Qt6 first:"
    echo "  sudo apt-get install qt6-base-dev qt6-base-dev-tools"
    exit 1
fi

# Check for required packages
echo "Checking dependencies..."

# Build tools
if ! command -v g++ &> /dev/null; then
    echo "ERROR: g++ not found!"
    echo "Installing build-essential..."
    sudo apt-get update
    sudo apt-get install -y build-essential
fi

# USB library
if ! pkg-config --exists libusb-1.0 2>/dev/null; then
    echo "ERROR: libusb-1.0 not found!"
    echo "Installing libusb-1.0..."
    sudo apt-get install -y libusb-1.0-0-dev
fi

# Create build directory
PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$PROJECT_DIR/build_qt6"

rm -rf "$BUILD_DIR"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

echo "Build directory: $BUILD_DIR"
echo ""

# Qt6 specific configurations
echo "Configuring for Qt6..."

# Use qmake
if [ "$QMAKE" = "qmake6" ]; then
    echo "Using qmake6..."
    qmake6 ../NewSPFlashTool.pro -spec linux-g++
else
    echo "Using qmake (Qt6)..."
    qmake ../NewSPFlashTool.pro -spec linux-g++
fi

# Compile
echo "Compiling..."
NUM_JOBS=$(nproc)
echo "Using $NUM_JOBS parallel jobs..."

if make -j$NUM_JOBS; then
    echo ""
    echo "=========================================="
    echo "✅ Build SUCCESSFUL!"
    echo "=========================================="
    echo "Executable: $BUILD_DIR/MaxRegnerFlashTool"
    echo ""
    echo "To run:"
    echo "  ./MaxRegnerFlashTool"
    echo ""
    echo "To install system-wide:"
    echo "  sudo make install"
else
    echo ""
    echo "❌ Build FAILED!"
    exit 1
fi
