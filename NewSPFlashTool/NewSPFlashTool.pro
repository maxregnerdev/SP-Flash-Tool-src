QT       += core gui network xml

TARGET = MaxRegnerFlashTool
TEMPLATE = app

# Input
HEADERS += \
    UI/MainWindow.h \
    UI/ModernMainWindow.h \
    UI/DashboardWidget.h \
    UI/DeviceManager.h \
    UI/FlasherWidget.h \
    UI/AdvancedOptions.h \
    UI/LogViewer.h \
    UI/SettingsDialog.h \
    UI/AboutDialog.h \
    UI/ProgressIndicator.h \
    UI/DeviceInfoPanel.h \
    UI/ScatterFileEditor.h \
    UI/MemoryBrowser.h \
    UI/BackupRestore.h \
    UI/MultiFlashManager.h \
    UI/ConnectionWizard.h \
    UI/StatisticsWidget.h \
    UI/QuickActions.h \
    UI/StatusBar.h \
    Core/FlashEngine.h \
    Core/DeviceDetector.h \
    Core/ScatterParser.h \
    Core/MemoryManager.h \
    Core/FlashOperation.h \
    Core/PartitionManager.h \
    Core/BootloaderHandler.h \
    Features/AutoConfig.h \
    Features/BatchFlasher.h \
    Features/ChecksumValidator.h \
    Features/FirmwareAnalyzer.h \
    Features/OTPHandler.h \
    Features/SecurityBypass.h \
    Features/PerformanceMonitor.h \
    Features/ErrorRecovery.h \
    Features/PreloaderFlashing.h \
    Features/PartitionBackup.h \
    Features/FormatTool.h \
    Features/MemoryTester.h \
    Features/ReadbackTool.h \
    Features/WriteMemoryTool.h \
    Settings/AppSettings.h \
    Settings/FlashProfile.h \
    Settings/ConnectionSettings.h \
    Settings/AdvancedSettings.h \
    Utils/Logger.h \
    Utils/FileUtils.h \
    Utils/VersionInfo.h \
    Utils/Validator.h \
    Utils/NetworkUtils.h \
    Utils/SystemInfo.h \
    Utils/NotificationManager.h \
    Utils/UpdateChecker.h

SOURCES += \
    UI/MainWindow.cpp \
    UI/ModernMainWindow.cpp \
    UI/DashboardWidget.cpp \
    UI/DeviceManager.cpp \
    UI/FlasherWidget.cpp \
    UI/AdvancedOptions.cpp \
    UI/LogViewer.cpp \
    UI/SettingsDialog.cpp \
    UI/AboutDialog.cpp \
    UI/ProgressIndicator.cpp \
    UI/DeviceInfoPanel.cpp \
    UI/ScatterFileEditor.cpp \
    UI/MemoryBrowser.cpp \
    UI/BackupRestore.cpp \
    UI/MultiFlashManager.cpp \
    UI/ConnectionWizard.cpp \
    UI/StatisticsWidget.cpp \
    UI/QuickActions.cpp \
    UI/StatusBar.cpp \
    Core/FlashEngine.cpp \
    Core/DeviceDetector.cpp \
    Core/ScatterParser.cpp \
    Core/MemoryManager.cpp \
    Core/FlashOperation.cpp \
    Core/PartitionManager.cpp \
    Core/BootloaderHandler.cpp \
    Features/AutoConfig.cpp \
    Features/BatchFlasher.cpp \
    Features/ChecksumValidator.cpp \
    Features/FirmwareAnalyzer.cpp \
    Features/OTPHandler.cpp \
    Features/SecurityBypass.cpp \
    Features/PerformanceMonitor.cpp \
    Features/ErrorRecovery.cpp \
    Features/PreloaderFlashing.cpp \
    Features/PartitionBackup.cpp \
    Features/FormatTool.cpp \
    Features/MemoryTester.cpp \
    Features/ReadbackTool.cpp \
    Features/WriteMemoryTool.cpp \
    Settings/AppSettings.cpp \
    Settings/FlashProfile.cpp \
    Settings/ConnectionSettings.cpp \
    Settings/AdvancedSettings.cpp \
    Utils/Logger.cpp \
    Utils/FileUtils.cpp \
    Utils/VersionInfo.cpp \
    Utils/Validator.cpp \
    Utils/NetworkUtils.cpp \
    Utils/SystemInfo.cpp \
    Utils/NotificationManager.cpp \
    Utils/UpdateChecker.cpp \
    main.cpp

FORMS += \
    UI/MainWindow.ui \
    UI/DashboardWidget.ui \
    UI/DeviceManager.ui \
    UI/FlasherWidget.ui \
    UI/AdvancedOptions.ui \
    UI/LogViewer.ui \
    UI/SettingsDialog.ui \
    UI/AboutDialog.ui \
    UI/ScatterFileEditor.ui \
    UI/MemoryBrowser.ui \
    UI/BackupRestore.ui \
    UI/MultiFlashManager.ui \
    UI/ConnectionWizard.ui \
    UI/StatisticsWidget.ui

RESOURCES += \
    Resources/app.qrc

# Qt 5.8 or higher required
QT += widgets printsupport

# Enable C++17
CONFIG += c++17

# High DPI support
QT += highdpi

# Windows specific
win32 {
    RC_FILE = Resources/flashtool.rc
    LIBS += -lsetupapi
    DEFINES += _WIN32_WINNT=0x0601
}

# Linux specific
linux {
    LIBS += -lusb-1.0
}

# macOS specific
macx {
    LIBS += -framework IOKit -framework CoreFoundation
}

# Version info
VERSION = 6.0.0

# Include paths
INCLUDEPATH += .

# Defines
DEFINES += QT_DEPRECATED_WARNINGS
DEFINES += MAXREGNER_FLASH_TOOL

# Output directory
DESTDIR = bin
MOC_DIR = build/moc
OBJECTS_DIR = build/obj
UI_DIR = build/ui
RCC_DIR = build/rcc

# Clean rules
QMAKE_CLEAN += build

# Enable parallel compilation
QMAKE_EXTRA_TARGETS += all

# Custom compiler flags
QMAKE_CXXFLAGS += -Wall -Wextra -std=c++17 -O2
QMAKE_CXXFLAGS_RELEASE += -DNDEBUG -O3
QMAKE_CXXFLAGS_DEBUG += -g -DDEBUG

# Precompiled headers
PRECOMPILED_HEADER = stdafx.h
