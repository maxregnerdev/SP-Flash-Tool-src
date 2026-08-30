# MaxRegner Flash Tool - Build Instructions

## 📋 Build Guide for Linux (Qt5 & Qt6 Support)

This project supports **both Qt5 (5.8+) and Qt6** for maximum compatibility.

---

## 🎯 Quick Start

### **For Qt6 (Recommended for new installations)**

```bash
# Install Qt6 and dependencies
sudo ./install_qt6_debian.sh

# Build the project
./build_qt6.sh
```

### **For Qt5 (For existing Qt5 systems)**

```bash
# Install Qt5 and dependencies
sudo apt-get install qt5-default qtbase5-dev qtchooser libusb-1.0-0-dev build-essential

# Build the project
./build_qt5.sh
```

---

## 📦 Qt6 Installation

### **Option 1: Automatic Installation (Recommended)**

```bash
# Make script executable
chmod +x install_qt6_debian.sh

# Run as root
sudo ./install_qt6_debian.sh
```

This script will:
- Detect your distribution (Debian/Ubuntu)
- Add necessary repositories
- Install Qt6 and all dependencies
- Set up environment variables
- Test the installation

### **Option 2: Manual Installation**

#### **Ubuntu 22.04+**

```bash
# Update packages
sudo apt-get update

# Install Qt6
sudo apt-get install -y qt6-base-dev qt6-base-dev-tools \
    libqt6core6 libqt6gui6 libqt6widgets6 libqt6network6 \
    libqt6printsupport6 qt6-qmake-qt6

# Install dependencies
sudo apt-get install -y build-essential g++ libusb-1.0-0-dev git
```

#### **Debian Testing/Unstable**

```bash
# Add testing repository
echo "deb http://deb.debian.org/debian testing main" | sudo tee /etc/apt/sources.list.d/testing.list

# Update and install
sudo apt-get update
sudo apt-get install -t testing -y qt6-base-dev qt6-base-dev-tools \
    libqt6core6 libqt6gui6 libqt6widgets6 libqt6network6 \
    libqt6printsupport6
```

#### **Debian Stable (Backports)**

```bash
# Add backports repository
echo "deb http://deb.debian.org/debian $(lsb_release -sc)-backports main" | sudo tee /etc/apt/sources.list.d/backports.list

# Update and install
sudo apt-get update
sudo apt-get install -t $(lsb_release -sc)-backports -y qt6-base-dev
```

---

## 📦 Qt5 Installation

### **Ubuntu/Debian**

```bash
# Update packages
sudo apt-get update

# Install Qt5
sudo apt-get install -y qt5-default qtbase5-dev qtchooser

# Install dependencies
sudo apt-get install -y build-essential g++ libusb-1.0-0-dev git
```

### **Fix Qt4/Qt5 Conflicts**

If you get errors about `/usr/lib/x86_64-linux-gnu/qt-default/qtchooser/default.conf`:

```bash
# Remove Qt4 completely
sudo apt-get remove --purge libqtcore4 libqt4-* qt4-*

# Clean up
sudo apt-get autoremove --purge -y
sudo apt-get clean

# Reinstall Qt5
sudo apt-get install -y qt5-default qtbase5-dev
```

---

## 🛠️ Building the Project

### **Using qmake (Both Qt5 and Qt6)**

#### **Create Build Directory**

```bash
mkdir build && cd build
```

#### **For Qt6**

```bash
# Use qmake6 or qmake (if it points to Qt6)
qmake6 ../NewSPFlashTool.pro -spec linux-g++

# Or if qmake points to Qt6
qmake ../NewSPFlashTool.pro -spec linux-g++

# Build
make -j$(nproc)
```

#### **For Qt5**

```bash
# Use qmake-qt5 or qmake (if it points to Qt5)
qmake-qt5 ../NewSPFlashTool.pro -spec linux-g++

# Or if qmake points to Qt5
qmake ../NewSPFlashTool.pro -spec linux-g++

# Build
make -j$(nproc)
```

### **Using CMake (Recommended for Qt6)**

```bash
# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build
cmake --build . -j$(nproc)
```

### **Using Build Scripts**

#### **For Qt6**

```bash
# Make executable
chmod +x build_qt6.sh

# Run build script
./build_qt6.sh
```

#### **For Qt5**

```bash
# Make executable
chmod +x build_qt5.sh

# Run build script
./build_qt5.sh
```

---

## 🏁 Running the Application

### **From Build Directory**

```bash
# After successful build
./MaxRegnerFlashTool
```

### **Install System-Wide**

```bash
sudo make install
```

Then run from anywhere:
```bash
MaxRegnerFlashTool
```

---

## 🐳 Docker Build

### **Using Docker (Guaranteed to work)**

```bash
# Build Docker image
docker build -t maxregner-flash-tool .

# Run container with GUI support
docker run -it --rm \
    --env="DISPLAY" \
    --env="QT_X11_NO_MITSHM=1" \
    --volume=/tmp/.X11-unix:/tmp/.X11-unix:rw \
    --device /dev/bus/usb \
    maxregner-flash-tool
```

### **Dockerfile**

```dockerfile
FROM ubuntu:22.04

RUN apt-get update && \
    apt-get install -y qt6-base-dev qt6-base-dev-tools \
    build-essential libusb-1.0-0-dev git && \
    apt-get clean && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY . .

RUN mkdir build && cd build && \
    qmake6 ../NewSPFlashTool.pro -spec linux-g++ && \
    make -j$(nproc)

CMD ["./build/MaxRegnerFlashTool"]
```

---

## 🔧 Environment Setup

### **Qt6 Environment Variables**

Add to your `~/.bashrc` or `~/.zshrc`:

```bash
export PATH=/usr/lib/x86_64-linux-gnu/qt6/bin:$PATH
export LD_LIBRARY_PATH=/usr/lib/x86_64-linux-gnu/qt6/lib:$LD_LIBRARY_PATH
export QT_PLUGIN_PATH=/usr/lib/x86_64-linux-gnu/qt6/plugins:$QT_PLUGIN_PATH
export QT_QPA_PLATFORM_PLUGIN_PATH=/usr/lib/x86_64-linux-gnu/qt6/plugins/platforms:$QT_QPA_PLATFORM_PLUGIN_PATH
```

Then reload:
```bash
source ~/.bashrc
```

### **Qt5 Environment Variables**

```bash
source /etc/profile.d/qt5.sh
```

---

## 📊 Build Configurations

### **Debug Build**

```bash
# For qmake
qmake ../NewSPFlashTool.pro -spec linux-g++ CONFIG+=debug
make

# For CMake
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .
```

### **Release Build (Optimized)**

```bash
# For qmake
qmake ../NewSPFlashTool.pro -spec linux-g++ CONFIG+=release
make

# For CMake
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
```

### **With High DPI Support**

```bash
qmake ../NewSPFlashTool.pro -spec linux-g++ CONFIG+=highdpi
make
```

---

## ⚡ Troubleshooting

### **Qt6 Not Found**

```bash
# Check if Qt6 is installed
qmake6 -version

# If not found, install Qt6
sudo ./install_qt6_debian.sh
```

### **Qt5 Not Found**

```bash
# Check if Qt5 is installed
qmake -version

# If not found, install Qt5
sudo apt-get install qt5-default qtbase5-dev
```

### **USB Access Denied**

```bash
# Add user to dialout group
sudo usermod -a -G dialout $USER

# Create udev rules for Mediatek devices
echo 'SUBSYSTEM=="usb", ATTR{idVendor}=="0e8d", MODE="0666"' | sudo tee /etc/udev/rules.d/99-mediatek.rules
sudo udevadm control --reload-rules
```

### **OpenGL Errors**

```bash
sudo apt-get install -y libgl1-mesa-dev libxcb-glx0-dev
```

### **Clean Build**

```bash
# Remove build directory
rm -rf build

# Create new build directory
mkdir build && cd build

# Rebuild
qmake ../NewSPFlashTool.pro -spec linux-g++
make clean
make -j$(nproc)
```

---

## 📝 Qt Version Compatibility

| Qt Version | Status | Notes |
|------------|--------|-------|
| Qt 5.8+ | ✅ Supported | Minimum required version |
| Qt 5.12+ | ✅ Recommended | LTS version |
| Qt 5.15+ | ✅ Recommended | Latest Qt5 LTS |
| Qt 6.0+ | ✅ Supported | Full support |
| Qt 6.2+ | ✅ Recommended | Latest stable Qt6 |

---

## 🎯 Platform Support

| Platform | Qt5 | Qt6 | Notes |
|----------|-----|-----|-------|
| Ubuntu 20.04 | ✅ | ❌ | Qt6 not in main repo |
| Ubuntu 22.04+ | ✅ | ✅ | Qt6 available |
| Debian Stable | ✅ | ❌ | Use backports |
| Debian Testing | ✅ | ✅ | Qt6 available |
| Debian Unstable | ✅ | ✅ | Qt6 available |
| Fedora 35+ | ✅ | ✅ | Both available |
| Arch Linux | ✅ | ✅ | Both available |

---

## 🔗 Useful Links

- [Qt Downloads](https://www.qt.io/download)
- [Qt Documentation](https://doc.qt.io/)
- [Debian Qt6 Packages](https://packages.debian.org/search?keywords=qt6)
- [Ubuntu Qt6 Packages](https://packages.ubuntu.com/search?keywords=qt6)

---

## ✅ Summary

1. **Install Qt5 or Qt6** (your choice)
2. **Install dependencies** (build-essential, libusb, etc.)
3. **Run build script** (`build_qt5.sh` or `build_qt6.sh`)
4. **Run application** (`./MaxRegnerFlashTool`)

**Recommended:** Use Qt6 for new installations, Qt5 for existing systems.

---

*Last updated: December 2024*
*MaxRegner Flash Tool v6.0.0*
