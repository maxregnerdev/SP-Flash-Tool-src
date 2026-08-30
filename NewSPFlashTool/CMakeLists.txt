cmake_minimum_required(VERSION 3.16)

# MaxRegner Flash Tool - CMake Configuration
# Supports Qt 5.8+ and Qt 6.x

project(MaxRegnerFlashTool VERSION 6.0.0 LANGUAGES CXX)

# C++17 required
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Qt version detection
set(QT_MIN_VERSION "5.8.0")

# Find Qt
if(NOT QT_VERSION)
    # Try to find Qt6 first
    find_package(Qt6 COMPONENTS Core Gui Widgets Network PrintSupport QUIET)
    
    if(Qt6_FOUND)
        set(QT_VERSION 6)
        message(STATUS "Building with Qt6")
        
        # Qt6 modules
        set(QT_LIBRARIES Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network Qt6::PrintSupport)
        
        # Qt6 specific includes
        target_compile_definitions(MaxRegnerFlashTool PRIVATE QT6_BUILD)
        
        # Qt6 compatibility
        add_definitions(-DQT_DEPRECATED_WARNINGS_SINCE=0x060000)
        
        # Qt6 Core5Compat for Qt5 compatibility
        find_package(Qt6Core5Compat CONFIG QUIET)
        if(Qt6Core5Compat_FOUND)
            list(APPEND QT_LIBRARIES Qt6::Core5Compat)
        endif()
    else()
        # Fall back to Qt5
        find_package(Qt5 COMPONENTS Core Gui Widgets Network PrintSupport QUIET)
        
        if(Qt5_FOUND)
            set(QT_VERSION 5)
            message(STATUS "Building with Qt5")
            
            # Qt5 modules
            set(QT_LIBRARIES Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Network Qt5::PrintSupport)
            
            # Qt5 specific defines
            target_compile_definitions(MaxRegnerFlashTool PRIVATE QT5_BUILD)
        else()
            message(FATAL_ERROR "Qt5 or Qt6 not found! Please install Qt 5.8+ or Qt6")
        endif()
    endif()
else()
    message(STATUS "Building with Qt${QT_VERSION}")
endif()

# Platform specific configurations
if(WIN32)
    add_definitions(-D_WIN32_WINNT=0x0601)
    find_library(SETUPAPI_LIB setupapi)
    if(SETUPAPI_LIB)
        list(APPEND EXTRA_LIBS ${SETUPAPI_LIB})
    endif()
elseif(UNIX AND NOT APPLE)
    find_package(PkgConfig QUIET)
    pkg_check_modules(USB REQUIRED libusb-1.0)
    if(USB_FOUND)
        list(APPEND EXTRA_LIBS ${USB_LIBRARIES})
        include_directories(${USB_INCLUDE_DIRS})
    endif()
elseif(APPLE)
    find_library(IOKIT_FRAMEWORK IOKit)
    find_library(COREFOUNDATION_FRAMEWORK CoreFoundation)
    if(IOKIT_FRAMEWORK AND COREFOUNDATION_FRAMEWORK)
        list(APPEND EXTRA_LIBS ${IOKIT_FRAMEWORK} ${COREFOUNDATION_FRAMEWORK})
    endif()
endif()

# Source files
file(GLOB HEADERS
    "UI/*.h"
    "Core/*.h"
    "Features/*.h"
    "Settings/*.h"
    "Utils/*.h"
)

file(GLOB SOURCES
    "UI/*.cpp"
    "Core/*.cpp"
    "Features/*.cpp"
    "Settings/*.cpp"
    "Utils/*.cpp"
    "main.cpp"
)

file(GLOB FORMS "UI/*.ui")
file(GLOB RESOURCES "Resources/*.qrc")

# Qt resources
if(Qt${QT_VERSION}_FOUND)
    if(QT_VERSION EQUAL 6)
        qt6_wrap_cpp(MOC_HEADERS ${HEADERS})
        qt6_wrap_ui(UI_HEADERS ${FORMS})
        qt6_add_resources(RCC_SOURCES ${RESOURCES})
    else()
        qt5_wrap_cpp(MOC_HEADERS ${HEADERS})
        qt5_wrap_ui(UI_HEADERS ${FORMS})
        qt5_add_resources(RCC_SOURCES ${RESOURCES})
    endif()
endif()

# Create executable
add_executable(MaxRegnerFlashTool
    ${SOURCES}
    ${MOC_HEADERS}
    ${UI_HEADERS}
    ${RCC_SOURCES}
)

# Link libraries
target_link_libraries(MaxRegnerFlashTool
    ${QT_LIBRARIES}
    ${EXTRA_LIBS}
)

# Include directories
target_include_directories(MaxRegnerFlashTool PRIVATE
    ${Qt${QT_VERSION}_INCLUDE_DIRS}
    .
)

# Compile options
target_compile_options(MaxRegnerFlashTool PRIVATE
    -Wall
    -Wextra
    -std=c++17
)

# Release/Debug configurations
set_target_properties(MaxRegnerFlashTool PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# Install target
install(TARGETS MaxRegnerFlashTool
    RUNTIME DESTINATION bin
    BUNDLE DESTINATION bin
)

# Platform specific post-build commands
if(WIN32)
    # Copy Qt DLLs on Windows
    add_custom_command(TARGET MaxRegnerFlashTool POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${Qt${QT_VERSION}_DIR}/bin"
        "$<TARGET_FILE_DIR:MaxRegnerFlashTool>"
        COMMENT "Copying Qt DLLs for Windows"
    )
endif()

# Version info
set_target_properties(MaxRegnerFlashTool PROPERTIES
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
)

# Enable High DPI support
target_compile_definitions(MaxRegnerFlashTool PRIVATE QT_ENABLE_HIGHDPI_SCALING)

# Output messages
message(STATUS "MaxRegner Flash Tool ${PROJECT_VERSION}")
message(STATUS "Building with Qt${QT_VERSION}")
message(STATUS "C++ Standard: C++17")
message(STATUS "Target: ${CMAKE_BUILD_TYPE}")
