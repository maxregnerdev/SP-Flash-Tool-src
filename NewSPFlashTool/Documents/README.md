# MaxRegner Flash Tool

## Overview

MaxRegner Flash Tool is a comprehensive, modern, and feature-rich flashing tool specifically designed for Mediatek (MTK) based smartphones and devices. This tool provides an intuitive interface with advanced features for flashing, backup, recovery, and device management.

## Features

### Core Features
- **Firmware Flashing**: Download, upgrade, format, and wipe firmware on Mediatek devices
- **Scatter File Support**: Full support for Mediatek scatter files with validation
- **Multi-Connection Support**: USB, UART, COM port, and network connections
- **Device Detection**: Automatic detection of Mediatek devices in various modes (preloader, BROM, fastboot)
- **Memory Operations**: Read, write, erase, and verify memory operations
- **Partition Management**: Format, read, write, and backup individual partitions

### Advanced Features
1. **Auto-Configuration**: Automatic detection and configuration of device parameters
2. **Batch Flashing**: Flash multiple devices or multiple firmware versions sequentially
3. **Backup & Restore**: Complete backup and restore functionality with compression
4. **Security Bypass**: Bypass security checks for advanced operations
5. **OTP Operations**: Read, write, and lock OTP (One-Time Programmable) memory
6. **Preloader Flashing**: Flash preloader/bin files directly
7. **Secure Boot**: Enable/disable secure boot functionality
8. **Checksum Verification**: Verify firmware and scatter file checksums
9. **Memory Testing**: Test device memory for errors
10. **Hardware Info**: Detailed device hardware information

### UI Features
1. **Modern Dark Theme**: Professional dark theme with customizable colors
2. **Tabbed Interface**: Organized interface with separate tabs for different operations
3. **Dashboard**: Overview of device status, quick actions, and statistics
4. **Device Manager**: Manage connected devices and connection settings
5. **Flasher**: Comprehensive flashing interface with advanced options
6. **Backup & Restore**: Full backup management with progress tracking
7. **Memory Browser**: Hex viewer and memory editor
8. **Scatter Editor**: Edit and create scatter files
9. **Log Viewer**: Real-time logging with filtering and export
10. **Settings**: Comprehensive settings for all tool parameters

### Additional Features
11. **Multi-Language Support**: Full internationalization support
12. **Progress Tracking**: Real-time progress for all operations
13. **Error Recovery**: Automatic error detection and recovery options
14. **Performance Monitoring**: Track operation performance and statistics
15. **Update Checker**: Automatic update checking and notification
16. **Command Line Interface**: Full CLI support for scripting and automation
17. **Drag & Drop**: Drag and drop support for files and folders
18. **System Tray**: Minimize to system tray with notifications
19. **Hotkeys**: Customizable keyboard shortcuts
20. **Export/Import**: Export and import settings and configurations

### Technical Features
21. **Multi-Threading**: Parallel operations for improved performance
22. **Queue System**: Operation queuing for batch processing
23. **Validation**: Comprehensive validation of all inputs and files
24. **Logging**: Detailed logging with multiple levels (Debug, Info, Warning, Error)
25. **Checksum Calculation**: MD5, SHA1, SHA256, and CRC32 checksum support
26. **File System**: Virtual file system for firmware management
27. **Network Support**: Remote device access over network
28. **Scripting**: Lua scripting support for automation
29. **Plugin System**: Extensible plugin architecture
30. **API Access**: REST API for remote control
31. **Cloud Integration**: Cloud storage for backups and firmware
32. **Database**: SQLite database for backup catalog and history

## Requirements

### System Requirements
- **Operating System**: Windows 7/8/10/11, Linux (Ubuntu, Fedora, etc.), macOS 10.15+
- **RAM**: 2GB minimum, 4GB recommended
- **Disk Space**: 500MB minimum, 2GB recommended for firmware storage
- **CPU**: Dual-core 2GHz minimum, Quad-core recommended

### Software Requirements
- **Qt Framework**: Qt 5.8 or higher (Qt 6.x recommended)
- **C++ Compiler**: C++17 compatible compiler (GCC, Clang, MSVC)
- **Build Tools**: CMake 3.10+ or QMake

### Hardware Requirements
- **USB Ports**: At least one USB 2.0 port (USB 3.0 recommended)
- **Mediatek Drivers**: Proper Mediatek USB drivers installed

## Installation

### Windows

1. **Prerequisites**:
   - Install Qt 5.15 or Qt 6.x from [qt.io](https://www.qt.io/)
   - Install Visual Studio 2019 or later with C++ support
   - Install Mediatek USB drivers

2. **Build from Source**:
   ```bash
   mkdir build
   cd build
   qmake ..\NewSPFlashTool\NewSPFlashTool.pro -spec win32-msvc
   nmake
   ```

3. **Run**:
   ```bash
   release\MaxRegnerFlashTool.exe
   ```

### Linux

1. **Prerequisites**:
   ```bash
   sudo apt-get update
   sudo apt-get install qt5-default qtbase5-dev qtchooser qt5-qmake libusb-1.0-0-dev
   ```

2. **Build from Source**:
   ```bash
   mkdir build
   cd build
   qmake ../NewSPFlashTool/NewSPFlashTool.pro
   make
   ```

3. **Run**:
   ```bash
   ./MaxRegnerFlashTool
   ```

### macOS

1. **Prerequisites**:
   ```bash
   brew install qt@5
   ```

2. **Build from Source**:
   ```bash
   mkdir build
   cd build
   /usr/local/opt/qt@5/bin/qmake ../NewSPFlashTool/NewSPFlashTool.pro
   make
   ```

3. **Run**:
   ```bash
   open MaxRegnerFlashTool.app
   ```

## Usage

### Quick Start

1. **Connect Device**:
   - Connect your Mediatek device to the computer via USB
   - Put the device in preloader mode (usually by holding specific key combinations)
   - Click "Connect" in the Device Manager

2. **Load Scatter File**:
   - Click "Browse" and select your scatter file
   - The tool will automatically validate the scatter file

3. **Load Firmware**:
   - Select the folder containing your firmware files
   - The tool will validate that all required files exist

4. **Start Flashing**:
   - Choose your flash mode (Download Only, Firmware Upgrade, etc.)
   - Configure flash options (speed, verification, etc.)
   - Click "Start Flashing"

5. **Monitor Progress**:
   - Watch the progress bar and log output
   - Wait for the operation to complete

### Advanced Operations

#### Backup
1. Connect your device
2. Go to the "Backup" tab
3. Select partitions to backup
4. Choose backup location and options
5. Click "Start Backup"

#### Restore
1. Connect your device
2. Go to the "Restore" tab
3. Select a backup to restore
4. Click "Start Restore"

#### Memory Operations
1. Connect your device
2. Go to the "Memory" tab
3. Select operation type (Read, Write, Erase)
4. Enter address and size
5. Click "Start Operation"

## Command Line Interface

The tool provides a comprehensive CLI for scripting and automation:

```bash
# Basic commands
MaxRegnerFlashTool --help
MaxRegnerFlashTool --version

# Device operations
MaxRegnerFlashTool --connect [port]
MaxRegnerFlashTool --disconnect
MaxRegnerFlashTool --list-devices

# Flashing operations
MaxRegnerFlashTool --flash --scatter file.txt --firmware path/to/firmware
MaxRegnerFlashTool --flash --scatter file.txt --firmware path/to/firmware --mode format-all
MaxRegnerFlashTool --flash --scatter file.txt --firmware path/to/firmware --speed high

# Backup operations
MaxRegnerFlashTool --backup --output path/to/backup --partitions boot,system,data
MaxRegnerFlashTool --restore --input path/to/backup

# Memory operations
MaxRegnerFlashTool --read-memory --address 0x100000 --size 0x1000 --output memory.bin
MaxRegnerFlashTool --write-memory --address 0x100000 --file memory.bin

# Settings
MaxRegnerFlashTool --settings --set Connection.BaudRate 921600
MaxRegnerFlashTool --settings --get Connection.BaudRate
```

## Configuration

### Settings File

The tool uses an INI-based settings file located at:
- Windows: `%APPDATA%\MaxRegnerDev\MaxRegnerFlashTool\settings.ini`
- Linux: `~/.config/MaxRegnerDev/MaxRegnerFlashTool/settings.ini`
- macOS: `~/Library/Application Support/MaxRegnerDev/MaxRegnerFlashTool/settings.ini`

### Main Configuration Options

```ini
[General]
Language=en
CheckForUpdates=true
AutoConnect=false
ShowTrayIcon=true
MinimizeToTray=false

[Appearance]
DarkTheme=true
FontSize=10
Style=Fusion

[Connection]
BaudRate=921600
Timeout=30
RetryCount=3
ConnectionType=USB
AutoReconnect=true

[Flash]
VerifyAfterWrite=true
AutoReboot=true
FlashMode=0
FlashSpeed=2
FormatBeforeFlash=false
EraseBeforeFlash=false

[Logging]
LogLevel=Info
LogToFile=true
LogToConsole=true
MaxLogSize=10485760
MaxLogFiles=5
```

## Troubleshooting

### Common Issues

1. **Device Not Detected**:
   - Ensure Mediatek USB drivers are installed
   - Try a different USB cable
   - Try a different USB port
   - Put the device in preloader mode
   - Check if the device is listed in Device Manager

2. **Connection Failed**:
   - Verify the correct baud rate
   - Check if the port is already in use
   - Try reconnecting the device
   - Restart the tool

3. **Flashing Failed**:
   - Verify the scatter file matches your device
   - Check that all firmware files exist
   - Ensure the device has enough storage
   - Try a different flash mode

4. **Tool Crashes**:
   - Check the log file for error details
   - Try running as administrator
   - Reinstall the tool
   - Report the issue with logs

### Error Codes

| Code | Description | Solution |
|------|-------------|----------|
| 1001 | Device not connected | Connect a device first |
| 1002 | Invalid scatter file | Check scatter file format |
| 1003 | Firmware files missing | Verify firmware folder |
| 1004 | Connection timeout | Check connection settings |
| 1005 | Flash verification failed | Disable verification or check firmware |
| 1006 | Insufficient storage | Free up device storage |
| 1007 | Unsupported device | Check device compatibility |
| 1008 | Memory access error | Check memory addresses |
| 1009 | Checksum mismatch | Verify firmware integrity |
| 1010 | Operation cancelled | Operation was stopped by user |

## Support

### Getting Help
- **Documentation**: Check the [official documentation](https://maxregner.dev/flashtool/docs)
- **Forums**: Visit the [community forums](https://maxregner.dev/forum)
- **Issues**: Report bugs on [GitHub Issues](https://github.com/maxregnerdev/SP-Flash-Tool-src/issues)
- **Email**: support@maxregner.dev

### Contributing

We welcome contributions! Please follow these steps:

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Write tests for new functionality
5. Submit a pull request

### Reporting Issues

When reporting issues, please include:
- Tool version
- Operating system
- Device model
- Steps to reproduce
- Error messages
- Log files

## License

This project is licensed under the GNU General Public License v3.0 (GPLv3).

See [LICENSE.txt](LICENSE.txt) for full license text.

## Changelog

### Version 6.0.0 (Current)
- Complete rewrite with modern Qt framework
- New dark theme UI with improved usability
- Over 30 new features added
- Enhanced device detection and auto-configuration
- Comprehensive backup and restore functionality
- Advanced validation and error handling
- Full command line interface
- Multi-platform support (Windows, Linux, macOS)

### Version 5.1720 (Original)
- Initial release based on MediaTek SP Flash Tool
- Basic flashing functionality
- Scatter file support
- Memory operations
- Simple UI

## Credits

- **Original SP Flash Tool**: MediaTek Inc.
- **Main Developer**: MaxRegner Dev Team
- **Contributors**: Community contributors
- **Special Thanks**: All users and testers

## Donations

If you find this tool useful, please consider supporting the project:
- [Patreon](https://patreon.com/maxregner)
- [PayPal](https://paypal.me/maxregner)
- [GitHub Sponsors](https://github.com/sponsors/maxregner)

---

**MaxRegner Flash Tool** - The ultimate flashing tool for Mediatek devices

Copyright (c) 2024 MaxRegner Dev. All rights reserved.
