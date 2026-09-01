#!/bin/bash

# MaxRegner UI - Linux Build Script
# Ultra Edition Build System

echo "=========================================="
echo "MaxRegner UI - Linux Build Script"
echo "=========================================="
echo ""

# Configuration
PROJECT_NAME="MaxRegnerUI"
PROJECT_FILE="MaxRegnerUI.pro"
BUILD_DIR="_Build_Linux"
OUTPUT_DIR="_Output"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Check if we're in the right directory
if [ ! -f "$PROJECT_FILE" ]; then
    echo -e "${RED}Error: $PROJECT_FILE not found!${NC}"
    echo "Please run this script from the SP-Flash-Tool-src directory"
    exit 1
fi

# Create build directory
if [ ! -d "$BUILD_DIR" ]; then
    echo -e "${BLUE}Creating build directory: $BUILD_DIR${NC}"
    mkdir -p "$BUILD_DIR"
fi

# Create output directory
if [ ! -d "$OUTPUT_DIR" ]; then
    echo -e "${BLUE}Creating output directory: $OUTPUT_DIR${NC}"
    mkdir -p "$OUTPUT_DIR"
fi

# Check for qmake
if ! command -v qmake &> /dev/null; then
    echo -e "${RED}Error: qmake not found!${NC}"
    echo "Please install Qt 4.8 or higher"
    exit 1
fi

# Check for Qt version
QT_VERSION=$(qmake -version 2>/dev/null | head -n1 | awk '{print $2}')
echo -e "${YELLOW}Detected Qt version: $QT_VERSION${NC}"

# Check Qt version compatibility
if [[ "$QT_VERSION" < "4.8" ]]; then
    echo -e "${RED}Error: Qt 4.8 or higher required!${NC}"
    exit 1
fi

# Check for make
if ! command -v make &> /dev/null; then
    echo -e "${RED}Error: make not found!${NC}"
    echo "Please install make"
    exit 1
fi

# Check for g++
if ! command -v g++ &> /dev/null; then
    echo -e "${RED}Error: g++ not found!${NC}"
    echo "Please install g++"
    exit 1
fi

# Clean previous build
echo -e "${YELLOW}Cleaning previous build...${NC}"
cd "$BUILD_DIR" && make clean 2>/dev/null
cd ..

# Copy project file to build directory
cp "$PROJECT_FILE" "$BUILD_DIR/"

# Build the project
echo -e "${GREEN}Building $PROJECT_NAME...${NC}"
cd "$BUILD_DIR"

qmake "$PROJECT_FILE" -spec linux-g++
if [ $? -ne 0 ]; then
    echo -e "${RED}Error: qmake failed!${NC}"
    exit 1
fi

echo -e "${BLUE}Running make...${NC}"
make -j$(nproc)
if [ $? -ne 0 ]; then
    echo -e "${RED}Error: make failed!${NC}"
    exit 1
fi

# Copy output files
echo -e "${GREEN}Build successful!${NC}"
echo -e "${BLUE}Copying files to output directory...${NC}"

# Copy executable
if [ -f "$PROJECT_NAME" ]; then
    cp "$PROJECT_NAME" "../$OUTPUT_DIR/"
    echo -e "${GREEN}Executable copied to: ../$OUTPUT_DIR/$PROJECT_NAME${NC}"
fi

# Copy resources
cd ..
if [ -d "UI/images" ]; then
    cp -r "UI/images" "$OUTPUT_DIR/" 2>/dev/null
fi

if [ -d "Lib" ]; then
    cp -r "Lib" "$OUTPUT_DIR/" 2>/dev/null
fi

# Set executable permissions
if [ -f "$OUTPUT_DIR/$PROJECT_NAME" ]; then
    chmod +x "$OUTPUT_DIR/$PROJECT_NAME"
fi

# Show summary
echo ""
echo "=========================================="
echo -e "${GREEN}Build Summary${NC}"
echo "=========================================="
echo "Project: $PROJECT_NAME"
echo "Qt Version: $QT_VERSION"
echo "Build Directory: $BUILD_DIR"
echo "Output Directory: $OUTPUT_DIR"
echo "Executable: $OUTPUT_DIR/$PROJECT_NAME"
echo ""

# Check if executable exists
if [ -f "$OUTPUT_DIR/$PROJECT_NAME" ]; then
    echo -e "${GREEN}Build completed successfully!${NC}"
    echo -e "${YELLOW}To run: cd $OUTPUT_DIR && ./$PROJECT_NAME${NC}"
else
    echo -e "${RED}Warning: Executable not found in output directory${NC}"
fi

echo "=========================================="
