#!/bin/bash
# MaxRegner UI - Compile Script

echo "=========================================="
echo "MaxRegner UI - Compilation Script"
echo "=========================================="

# Create output directory
mkdir -p _Output

# Try to compile with qmake
if command -v qmake &>/dev/null; then
    echo "Found qmake, attempting to compile..."
    qmake MaxRegnerUI.pro -o Makefile
    if [ $? -eq 0 ]; then
        make -j$(nproc)
        if [ $? -eq 0 ]; then
            echo "Compilation successful!"
            mv MaxRegnerUI _Output/ 2>/dev/null
            mv release/MaxRegnerUI _Output/ 2>/dev/null
            mv debug/MaxRegnerUI _Output/ 2>/dev/null
        else
            echo "Make failed"
        fi
    else
        echo "qmake failed"
    fi
else
    echo "qmake not found, trying to use existing Makefile..."
    if [ -f Makefile ]; then
        make -j$(nproc)
    else
        echo "No Makefile found"
    fi
fi

echo "Compilation process completed"
