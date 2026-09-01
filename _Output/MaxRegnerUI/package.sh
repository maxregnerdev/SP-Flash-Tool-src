#!/bin/bash

# MaxRegner UI - Package Script
# Creates a distributable zip archive

echo "=========================================="
echo "MaxRegner UI - Package Script"
echo "=========================================="
echo ""

# Configuration
PROJECT_NAME="MaxRegnerUI"
VERSION="1.0.0"
PACKAGE_NAME="${PROJECT_NAME}-${VERSION}-Ultra-Edition"
OUTPUT_DIR="_Output"
PACKAGE_DIR="_Package"
ZIP_FILE="${PACKAGE_NAME}.zip"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Check if we're in the right directory
if [ ! -d "MaxRegnerUI" ]; then
    echo -e "${RED}Error: MaxRegnerUI directory not found!${NC}"
    echo "Please run this script from the SP-Flash-Tool-src directory"
    exit 1
fi

# Check if output directory exists
if [ ! -d "$OUTPUT_DIR" ]; then
    echo -e "${RED}Error: $OUTPUT_DIR directory not found!${NC}"
    echo "Please build the project first"
    exit 1
fi

# Check if executable exists
if [ ! -f "$OUTPUT_DIR/$PROJECT_NAME" ] && [ ! -f "$OUTPUT_DIR/$PROJECT_NAME.exe" ]; then
    echo -e "${RED}Error: Executable not found in $OUTPUT_DIR!${NC}"
    echo "Please build the project first"
    exit 1
fi

# Create package directory
echo -e "${BLUE}Creating package directory: $PACKAGE_DIR${NC}"
rm -rf "$PACKAGE_DIR"
mkdir -p "$PACKAGE_DIR"

# Copy executable
echo -e "${BLUE}Copying executable...${NC}"
if [ -f "$OUTPUT_DIR/$PROJECT_NAME" ]; then
    cp "$OUTPUT_DIR/$PROJECT_NAME" "$PACKAGE_DIR/"
    chmod +x "$PACKAGE_DIR/$PROJECT_NAME"
elif [ -f "$OUTPUT_DIR/$PROJECT_NAME.exe" ]; then
    cp "$OUTPUT_DIR/$PROJECT_NAME.exe" "$PACKAGE_DIR/"
fi

# Copy MaxRegnerUI directory
echo -e "${BLUE}Copying MaxRegnerUI source...${NC}"
cp -r "MaxRegnerUI" "$PACKAGE_DIR/" 2>/dev/null

# Copy README
echo -e "${BLUE}Copying documentation...${NC}"
cp "MaxRegnerUI/README.md" "$PACKAGE_DIR/" 2>/dev/null

# Copy resources
echo -e "${BLUE}Copying resources...${NC}"
if [ -d "UI/images" ]; then
    cp -r "UI/images" "$PACKAGE_DIR/" 2>/dev/null
fi

if [ -d "Lib" ]; then
    cp -r "Lib" "$PACKAGE_DIR/" 2>/dev/null
fi

# Copy original files
echo -e "${BLUE}Copying original SP Flash Tool files...${NC}"
cp "SPFlashToolAPCore.pro" "$PACKAGE_DIR/" 2>/dev/null
cp "main.cpp" "$PACKAGE_DIR/" 2>/dev/null
cp "FlashToolApp.cpp" "$PACKAGE_DIR/" 2>/dev/null
cp "FlashToolApp.h" "$PACKAGE_DIR/" 2>/dev/null

# Copy license
echo -e "${BLUE}Copying license...${NC}"
cp "LICENSE.txt" "$PACKAGE_DIR/" 2>/dev/null
cp "README.md" "$PACKAGE_DIR/SP-Flash-Tool-README.md" 2>/dev/null

# Create package info file
echo -e "${BLUE}Creating package info...${NC}"
cat > "$PACKAGE_DIR/PACKAGE_INFO.txt" << EOF
MaxRegner UI - Ultra Edition
==========================================
Version: $VERSION
Build Date: $(date)
Project: SP Flash Tool with MaxRegner UI

10 Ultra Cool Flashing Features:
1. Turbo Flash - Maximum speed flashing
2. Quantum Flash - Entangled state flashing
3. Neural Flash - AI-powered optimization
4. Plasma Flash - Ionized data transfer
5. Holographic Flash - 3D projection flashing
6. Teleport Flash - Instant data transfer
7. Time Warp Flash - Temporal flashing
8. Gravity Flash - Gravitational wave transfer
9. DNA Flash - Genetic code modification
10. Singularity Flash - Infinite density flashing

UI Features:
- Futuristic dark theme
- Animated UI elements
- Real-time statistics
- Cross-platform support

Requirements:
- Qt 4.8 or higher
- C++11 compiler support

License: See LICENSE.txt
Credits: MaxRegner Dev
EOF

# Create version file
echo -e "${BLUE}Creating version file...${NC}"
echo "MAXREGNER_UI_VERSION=$VERSION" > "$PACKAGE_DIR/version.txt"
echo "BUILD_DATE=$(date)" >> "$PACKAGE_DIR/version.txt"

# Create zip archive
echo -e "${BLUE}Creating zip archive...${NC}"
cd "$PACKAGE_DIR"
zip -rq "../$ZIP_FILE" *
cd ..

# Verify zip file
if [ -f "$ZIP_FILE" ]; then
    echo -e "${GREEN}Package created successfully!${NC}"
    ZIP_SIZE=$(du -h "$ZIP_FILE" | cut -f1)
    echo -e "${YELLOW}Package: $ZIP_FILE${NC}"
    echo -e "${YELLOW}Size: $ZIP_SIZE${NC}"
    echo ""
    echo "Files included:"
    zipinfo -1 "$ZIP_FILE" | head -20
    echo ""
    echo -e "${GREEN}Package ready for distribution!${NC}"
else
    echo -e "${RED}Error: Failed to create zip file${NC}"
    exit 1
fi

echo "=========================================="
