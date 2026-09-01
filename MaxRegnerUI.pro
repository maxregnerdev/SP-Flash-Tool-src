# -------------------------------------------------
# MaxRegner UI Project File
# Ultra Edition for SP Flash Tool
# Created by MaxRegner Dev
# -------------------------------------------------

TARGET = MaxRegnerUI
QT += core gui xmlpatterns webkit network

DEFINES += QT_NO_CAST_FROM_CAST

TEMPLATE = app

# MaxRegner UI specific defines
DEFINES += MAXREGNER_UI
DEFINES += ULTRA_EDITION

# Configuration
CONFIG += c++11
CONFIG += release

# Include paths
INCLUDEPATH += $$PWD/MaxRegnerUI/src
INCLUDEPATH += $$PWD/MaxRegnerUI/src/features
INCLUDEPATH += $$PWD/MaxRegnerUI/forms
INCLUDEPATH += $$PWD/UI/src
INCLUDEPATH += $$PWD/UI/forms

# Source files
SOURCES += \
    MaxRegnerUI/main.cpp \
    MaxRegnerUI/src/MaxRegnerMainWindow.cpp \
    MaxRegnerUI/src/features/TurboFlashFeature.cpp \
    MaxRegnerUI/src/features/QuantumFlashFeature.cpp \
    MaxRegnerUI/src/features/NeuralFlashFeature.cpp \
    MaxRegnerUI/src/features/PlasmaFlashFeature.cpp \
    MaxRegnerUI/src/features/HolographicFlashFeature.cpp \
    MaxRegnerUI/src/features/TeleportFlashFeature.cpp \
    MaxRegnerUI/src/features/TimeWarpFlashFeature.cpp \
    MaxRegnerUI/src/features/GravityFlashFeature.cpp \
    MaxRegnerUI/src/features/DNAFlashFeature.cpp \
    MaxRegnerUI/src/features/SingularityFlashFeature.cpp

# Header files
HEADERS += \
    MaxRegnerUI/src/MaxRegnerMainWindow.h \
    MaxRegnerUI/src/features/TurboFlashFeature.h \
    MaxRegnerUI/src/features/QuantumFlashFeature.h \
    MaxRegnerUI/src/features/NeuralFlashFeature.h \
    MaxRegnerUI/src/features/PlasmaFlashFeature.h \
    MaxRegnerUI/src/features/HolographicFlashFeature.h \
    MaxRegnerUI/src/features/TeleportFlashFeature.h \
    MaxRegnerUI/src/features/TimeWarpFlashFeature.h \
    MaxRegnerUI/src/features/GravityFlashFeature.h \
    MaxRegnerUI/src/features/DNAFlashFeature.h \
    MaxRegnerUI/src/features/SingularityFlashFeature.h

# UI files
FORMS += \
    MaxRegnerUI/forms/MaxRegnerMainWindow.ui

# Resources
RESOURCES += \
    UI/icon.qrc \
    UI/translations.qrc \
    UI/html.qrc

RC_FILE = UI/flashtool.rc

# Output configuration
win32:TARGET_FILE = $$quote($$OUT_PWD)/MaxRegnerUI.exe
unix:TARGET_FILE += $$quote($$OUT_PWD)/MaxRegnerUI

# Library paths
win32:LIBS += -L$$quote($$PWD/Lib) \
    -L$$quote($$PWD/lib) \
    -L$$quote($$PWD/lib/QtWin) \
    -lFlashToolLib \
    -lFlashtoollibEx \
    -lSLA_Challenge

unix:LIBS += -L$$quote($$PWD/Lib) \
    -L$$quote($$PWD/Lib/QtLinux) \
    -lflashtool \
    -lflashtoolEx \
    -lsla_challenge

# Platform specific settings
win32:{
    DEFINES += "_CRT_SECURE_NO_WARNINGS"
    QMAKE_LFLAGS += -static-libgcc -static-libstdc++
}

unix:{
    DEFINES += "_LINUX"
    QMAKE_LFLAGS += -Wl,-rpath,. \
        -Wl,-rpath,lib \
        -Wl,-rpath,qt
}

# Compiler flags
QMAKE_CXXFLAGS += -Wall -Wextra -O2
QMAKE_CFLAGS += -Wall -Wextra -O2

# MISC files
MISC_FILES = \
    $$PWD/Lib/*.xml \
    $$PWD/Lib/*.bin \
    $$PWD/*.sh \
    $$PWD/Lib/*.xsd \
    MaxRegnerUI/README.md \
    MaxRegnerUI/LICENSE.txt

# Windows specific
win32:MISC_FILES = $$replace(MISC_FILES, /, \\\\\)
win32:RELEASE_LIBRARY_FILES = $$PWD/Lib/*.lib $$PWD/lib/*.dll $$PWD/Lib/QtWin/*.lib $$PWD/lib/QtWin/*.dll
win32:RELEASE_LIBRARY_FILES = $$replace(RELEASE_LIBRARY_FILES, /, \\\\\)
win32:TARGET_FILE = $$replace(TARGET_FILE, /, \\\\\)
win32:COMMAND_SEPERATE = &

# Unix specific
unix:MISC_FILES = $$replace(MISC_FILES, \\\\, /)
unix:RELEASE_LIBRARY_FILES = $$PWD/Lib/*.so* $$PWD/Lib/QtLinux/*.so*
unix:RELEASE_LIBRARY_FILES = $$replace(RELEASE_LIBRARY_FILES, \\\\, /)
unix:TARGET_FILE = $$replace(TARGET_FILE, \\\\, /)
unix:COMMAND_SEPERATE = ;
