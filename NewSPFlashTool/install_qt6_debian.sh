#!/bin/bash

# Qt6 Installation Script for Debian/Ubuntu
# This script installs Qt6 and all required dependencies

set -e

echo "=========================================="
echo "Qt6 Installation for MaxRegner Flash Tool"
echo "=========================================="

# Check if running as root
if [ "$(id -u)" -ne 0 ]; then
    echo "This script must be run as root or with sudo"
    echo "Try: sudo $0"
    exit 1
fi

# Detect distribution
if [ -f /etc/debian_version ]; then
    DISTRO="debian"
    echo "Detected: Debian"
elif [ -f /etc/os-release ]; then
    . /etc/os-release
    if [ "$ID" = "ubuntu" ]; then
        DISTRO="ubuntu"
        echo "Detected: Ubuntu"
    else
        DISTRO="debian"
        echo "Detected: Debian-based"
    fi
else
    echo "ERROR: Unsupported distribution"
    exit 1
fi

# Update package lists
echo "Updating package lists..."
apt-get update

# Install Qt6 from official Debian/Ubuntu repositories
if [ "$DISTRO" = "ubuntu" ]; then
    # Ubuntu 22.04+ has Qt6 in main repo
    echo "Installing Qt6 from Ubuntu repositories..."
    apt-get install -y qt6-base-dev qt6-base-dev-tools qt6-base-private-dev \
        libqt6core6 libqt6gui6 libqt6widgets6 libqt6network6 \
        libqt6printsupport6 qt6-qmake-qt6 qt6-l10n-tools
elif [ "$DISTRO" = "debian" ]; then
    # Debian Testing/Unstable has Qt6
    echo "Adding Debian Testing repository for Qt6..."
    if ! grep -q "testing" /etc/apt/sources.list; then
        echo "deb http://deb.debian.org/debian testing main" >> /etc/apt/sources.list
        apt-get update
    fi
    
    echo "Installing Qt6 from Debian Testing..."
    apt-get install -t testing -y qt6-base-dev qt6-base-dev-tools \
        libqt6core6 libqt6gui6 libqt6widgets6 libqt6network6 \
        libqt6printsupport6 qt6-qmake-qt6
fi

# Install additional dependencies
echo "Installing additional dependencies..."
apt-get install -y build-essential g++ libusb-1.0-0-dev git pkg-config \
    libgl1-mesa-dev libxcb-glx0-dev libxcb-xinerama0-dev

# Qt6 environment setup
echo "Setting up Qt6 environment..."

# Create Qt6 configuration
cat > /etc/profile.d/qt6.sh << 'EOF'
# Qt6 environment variables
export PATH=/usr/lib/x86_64-linux-gnu/qt6/bin:$PATH
export LD_LIBRARY_PATH=/usr/lib/x86_64-linux-gnu/qt6/lib:$LD_LIBRARY_PATH
export QT_PLUGIN_PATH=/usr/lib/x86_64-linux-gnu/qt6/plugins:$QT_PLUGIN_PATH
export QT_QPA_PLATFORM_PLUGIN_PATH=/usr/lib/x86_64-linux-gnu/qt6/plugins/platforms:$QT_QPA_PLATFORM_PLUGIN_PATH
EOF

# Load Qt6 environment
source /etc/profile.d/qt6.sh

# Verify installation
echo "Verifying Qt6 installation..."
if command -v qmake6 &> /dev/null; then
    echo "✓ qmake6: $(qmake6 -version 2>&1 | head -1)"
elif command -v qmake &> /dev/null; then
    QMAKE_VERSION=$(qmake -version 2>&1 | head -1)
    if [[ $QMAKE_VERSION == *"6."* ]]; then
        echo "✓ qmake: $QMAKE_VERSION"
    else
        echo "✗ Qt6 not found in PATH"
        echo "Please check /usr/lib/x86_64-linux-gnu/qt6/bin/qmake"
    fi
else
    echo "✗ Qt6 not found!"
    echo "Please check the installation"
    exit 1
fi

# Test Qt6 with a simple project
echo "Testing Qt6..."
mkdir -p /tmp/qt6_test
cd /tmp/qt6_test

cat > test.pro << 'EOF'
QT += core gui
TARGET = test
TEMPLATE = app
SOURCES += main.cpp
EOF

cat > main.cpp << 'EOF'
#include <QApplication>
#include <QLabel>
int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    QLabel l("Qt6 Test");
    l.show();
    return a.exec();
}
EOF

if qmake6 test.pro -spec linux-g++ 2>/dev/null || qmake test.pro -spec linux-g++ 2>/dev/null; then
    if make -j$(nproc) > /dev/null 2>&1; then
        echo "✓ Qt6 test compilation successful"
        rm -rf /tmp/qt6_test
    else
        echo "✗ Qt6 test compilation failed"
        rm -rf /tmp/qt6_test
        exit 1
    fi
else
    echo "✗ Qt6 qmake failed"
    rm -rf /tmp/qt6_test
    exit 1
fi

echo ""
echo "=========================================="
echo "✅ Qt6 Installation SUCCESSFUL!"
echo "=========================================="
echo ""
echo "Qt6 is now installed and ready for use."
echo "You can now build MaxRegner Flash Tool with:"
echo "  cd NewSPFlashTool"
echo "  ./build_qt6.sh"
echo ""
echo "Or manually:"
echo "  qmake6 NewSPFlashTool.pro -spec linux-g++"
echo "  make -j$(nproc)"
