#!/bin/bash

# MaxRegner Flash Tool - Qt5 Build Script for Linux amd64
# This script builds the project with Qt5

set -e

echo "=========================================="
echo "MaxRegner Flash Tool - Qt5 Build Script"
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

# Check for Qt5
QT5_FOUND=0
if command -v qmake &> /dev/null; then
    QMAKE_VERSION=$(qmake -version 2>&1 | head -1)
    if [[ $QMAKE_VERSION == *"5."* ]]; then
        QT5_FOUND=1
        QMAKE="qmake"
        echo "✓ Qt5 found (qmake)"
    fi
fi

# Try qmake-qt5
if [ $QT5_FOUND -eq 0 ] && command -v qmake-qt5 &> /dev/null; then
    QT5_FOUND=1
    QMAKE="qmake-qt5"
    echo "✓ Qt5 found (qmake-qt5)"
fi

if [ $QT5_FOUND -eq 0 ]; then
    echo "ERROR: Qt5 not found!"
    echo "Please install Qt5 first:"
    echo "  sudo apt-get install qt5-default qtbase5-dev qtchooser"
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
BUILD_DIR="$PROJECT_DIR/build_qt5"

rm -rf "$BUILD_DIR"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

echo "Build directory: $BUILD_DIR"
echo ""

# Qt5 specific configurations
echo "Configuring for Qt5..."

# Set Qt5 environment
source /etc/profile.d/qt5.sh 2>/dev/null || true

# Use qmake
if [ "$QMAKE" = "qmake-qt5" ]; then
    echo "Using qmake-qt5..."
    qmake-qt5 ../NewSPFlashTool.pro -spec linux-g++
else
    echo "Using qmake..."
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
