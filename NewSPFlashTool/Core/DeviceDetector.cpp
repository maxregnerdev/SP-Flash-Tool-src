#include "DeviceDetector.h"
#include "../Utils/Logger.h"
#include "../Utils/SystemInfo.h"
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QThread>
#include <QTimer>
#include <QSettings>

class DeviceInfo
{
public:
    QString model;
    QString serial;
    QString hardware;
    QString software;
    QString chipInfo;
    QString storageInfo;
    QString port;
    DeviceDetector::ConnectionType connectionType;
    DeviceDetector::DeviceType deviceType;
};

DeviceDetector::DeviceDetector(QObject *parent) :
    QObject(parent),
    m_deviceInfo(std::make_unique<DeviceInfo>()),
    m_connected(false),
    m_responsive(false),
    m_connectionType(USB),
    m_detectionMode(AUTO),
    m_baudRate(921600),
    m_timeout(5),
    m_autoReconnect(true),
    m_lastErrorCode(0)
{
    setupConnections();
    LOG_INFO("DeviceDetector initialized");
}

DeviceDetector::~DeviceDetector()
{
    disconnectDevice();
    LOG_INFO("DeviceDetector destroyed");
}

void DeviceDetector::setupConnections()
{
    // Setup port monitoring timer
    QTimer *portTimer = new QTimer(this);
    connect(portTimer, &QTimer::timeout, this, &DeviceDetector::checkPorts);
    portTimer->start(5000); // Check ports every 5 seconds
}

bool DeviceDetector::detectDevice()
{
    QMutexLocker locker(&m_mutex);
    
    LOG_INFO("Starting device detection");
    
    // Clear previous device info
    clearDeviceInfo();
    
    // Try different detection methods based on mode
    switch (m_detectionMode) {
    case AUTO:
        if (detectOnWindows()) {
            break;
        }
        if (detectOnLinux()) {
            break;
        }
        if (detectOnMac()) {
            break;
        }
        
        // Fallback to USB detection
        if (detectUsbDevices()) {
            break;
        }
        
        // Fallback to serial port detection
        if (detectSerialPorts()) {
            break;
        }
        break;
        
    case MANUAL:
        // Manual detection would be triggered by user action
        break;
        
    case FORCE_USB:
        if (!detectUsbDevices()) {
            m_lastError = "No Mediatek USB device detected";
            m_lastErrorCode = -1;
            return false;
        }
        break;
        
    case FORCE_UART:
        if (!detectSerialPorts()) {
            m_lastError = "No Mediatek UART device detected";
            m_lastErrorCode = -2;
            return false;
        }
        break;
    }
    
    // If device detected, read info
    if (m_connected) {
        if (!readDeviceInfo()) {
            m_lastError = "Failed to read device information";
            m_lastErrorCode = -3;
            disconnectDevice();
            return false;
        }
        
        if (!validateConnection()) {
            m_lastError = "Device connection validation failed";
            m_lastErrorCode = -4;
            disconnectDevice();
            return false;
        }
        
        LOG_INFO("Device detected and validated: " + m_deviceInfo->model);
        emit deviceDetected(m_deviceInfo->model + " (" + m_connectionPort + ")");
        return true;
    }
    
    m_lastError = "No Mediatek device detected";
    m_lastErrorCode = -5;
    return false;
}

bool DeviceDetector::connectToPort(const QString& port)
{
    QMutexLocker locker(&m_mutex);
    
    LOG_INFO("Connecting to port: " + port);
    
    // Clear previous device info
    clearDeviceInfo();
    
    // Check if port exists
    QSerialPortInfo portInfo(port);
    if (!portInfo.isValid()) {
        m_lastError = "Invalid port: " + port;
        m_lastErrorCode = -10;
        return false;
    }
    
    // Store connection port
    m_connectionPort = port;
    m_connectionType = COM_PORT;
    
    // Try to connect
    QSerialPort serialPort;
    serialPort.setPortName(port);
    serialPort.setBaudRate(m_baudRate);
    serialPort.setDataBits(QSerialPort::Data8);
    serialPort.setParity(QSerialPort::NoParity);
    serialPort.setStopBits(QSerialPort::OneStop);
    serialPort.setFlowControl(QSerialPort::NoFlowControl);
    
    if (!serialPort.open(QIODevice::ReadWrite)) {
        m_lastError = "Failed to open port: " + serialPort.errorString();
        m_lastErrorCode = -11;
        return false;
    }
    
    // Test connection with handshake
    if (!sendHandshake()) {
        serialPort.close();
        m_lastError = "Handshake failed with device";
        m_lastErrorCode = -12;
        return false;
    }
    
    // Connection successful
    m_connected = true;
    m_responsive = true;
    serialPort.close();
    
    // Read device info
    if (!readDeviceInfo()) {
        m_lastError = "Failed to read device information";
        m_lastErrorCode = -13;
        disconnectDevice();
        return false;
    }
    
    // Detect device type
    if (!detectDeviceType()) {
        LOG_WARNING("Could not detect device type");
    }
    
    LOG_INFO("Connected to device on port: " + port);
    emit deviceConnected(port);
    
    return true;
}

bool DeviceDetector::disconnectDevice()
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        LOG_WARNING("No device connected");
        return false;
    }
    
    // Close any open connections
    // (In a real implementation, we would close the actual connections here)
    
    clearDeviceInfo();
    m_connected = false;
    m_responsive = false;
    m_connectionPort.clear();
    
    LOG_INFO("Device disconnected");
    emit deviceDisconnected();
    
    return true;
}

bool DeviceDetector::isDeviceConnected() const
{
    QMutexLocker locker(&m_mutex);
    return m_connected;
}

bool DeviceDetector::isDeviceResponsive() const
{
    QMutexLocker locker(&m_mutex);
    return m_connected && m_responsive;
}

QString DeviceDetector::getDeviceInfo() const
{
    QMutexLocker locker(&m_mutex);
    if (!m_connected) return "No device connected";
    
    QString info = "Model: " + m_deviceInfo->model + "\n";
    info += "Serial: " + m_deviceInfo->serial + "\n";
    info += "Hardware: " + m_deviceInfo->hardware + "\n";
    info += "Software: " + m_deviceInfo->software + "\n";
    info += "Chip: " + m_deviceInfo->chipInfo + "\n";
    info += "Storage: " + m_deviceInfo->storageInfo + "\n";
    info += "Port: " + m_connectionPort;
    
    return info;
}

QString DeviceDetector::getDeviceModel() const
{
    QMutexLocker locker(&m_mutex);
    return m_deviceInfo->model;
}

QString DeviceDetector::getDeviceSerial() const
{
    QMutexLocker locker(&m_mutex);
    return m_deviceInfo->serial;
}

QString DeviceDetector::getDeviceHardware() const
{
    QMutexLocker locker(&m_mutex);
    return m_deviceInfo->hardware;
}

QString DeviceDetector::getDeviceSoftware() const
{
    QMutexLocker locker(&m_mutex);
    return m_deviceInfo->software;
}

QString DeviceDetector::getDeviceChipInfo() const
{
    QMutexLocker locker(&m_mutex);
    return m_deviceInfo->chipInfo;
}

QString DeviceDetector::getDeviceStorageInfo() const
{
    QMutexLocker locker(&m_mutex);
    return m_deviceInfo->storageInfo;
}

QString DeviceDetector::getConnectionPort() const
{
    QMutexLocker locker(&m_mutex);
    return m_connectionPort;
}

bool DeviceDetector::supportsHardwareInfo() const
{
    return true; // All Mediatek devices support hardware info
}

bool DeviceDetector::supportsFastBoot() const
{
    QMutexLocker locker(&m_mutex);
    // Check if device supports fastboot
    return m_deviceInfo->deviceType == MEDIATEK;
}

bool DeviceDetector::supportsPreloaderMode() const
{
    QMutexLocker locker(&m_mutex);
    // Most Mediatek devices support preloader mode
    return m_deviceInfo->deviceType == MEDIATEK;
}

bool DeviceDetector::supportsBromMode() const
{
    QMutexLocker locker(&m_mutex);
    // Check if device supports BROM mode
    return m_deviceInfo->deviceType == MEDIATEK;
}

bool DeviceDetector::detectPreloaderPort()
{
    QMutexLocker locker(&m_mutex);
    
    QStringList ports = getAvailablePorts();
    foreach (const QString& port, ports) {
        if (isPreloaderPort(port)) {
            m_connectionPort = port;
            m_connectionType = COM_PORT;
            return true;
        }
    }
    
    return false;
}

bool DeviceDetector::detectBromPort()
{
    QMutexLocker locker(&m_mutex);
    
    QStringList ports = getAvailablePorts();
    foreach (const QString& port, ports) {
        if (isBromPort(port)) {
            m_connectionPort = port;
            m_connectionType = COM_PORT;
            return true;
        }
    }
    
    return false;
}

bool DeviceDetector::detectFastbootPort()
{
    QMutexLocker locker(&m_mutex);
    
    QStringList ports = getAvailablePorts();
    foreach (const QString& port, ports) {
        // In a real implementation, we would check for fastboot mode
        // This is a placeholder for the actual detection logic
    }
    
    return false;
}

bool DeviceDetector::detectMtkDaPort()
{
    QMutexLocker locker(&m_mutex);
    
    QStringList ports = getAvailablePorts();
    foreach (const QString& port, ports) {
        if (isMtkPort(port)) {
            m_connectionPort = port;
            m_connectionType = COM_PORT;
            return true;
        }
    }
    
    return false;
}

QStringList DeviceDetector::getAvailablePorts()
{
    QMutexLocker locker(&m_mutex);
    
    QStringList ports;
    foreach (const QSerialPortInfo &portInfo, QSerialPortInfo::availablePorts()) {
        ports << portInfo.portName();
    }
    
    return ports;
}

QStringList DeviceDetector::getMtkPorts()
{
    QMutexLocker locker(&m_mutex);
    
    QStringList mtkPorts;
    foreach (const QString& port, getAvailablePorts()) {
        if (isMtkPort(port)) {
            mtkPorts << port;
        }
    }
    
    return mtkPorts;
}

bool DeviceDetector::isMtkPort(const QString& port)
{
    QMutexLocker locker(&m_mutex);
    
    // In a real implementation, we would check the port's VID/PID
    // or send a handshake command to identify Mediatek devices
    
    // For now, we'll use a simple heuristic based on port name
    // This is a placeholder and should be replaced with actual detection
    
    QString portLower = port.toLower();
    if (portLower.contains("com") || portLower.contains("tty")) {
        // Check if this is a known Mediatek port pattern
        // This is a simplified detection
        return true;
    }
    
    return false;
}

bool DeviceDetector::isPreloaderPort(const QString& port)
{
    QMutexLocker locker(&m_mutex);
    
    // In a real implementation, we would check if the port is in preloader mode
    // This is a placeholder
    
    return isMtkPort(port);
}

bool DeviceDetector::isBromPort(const QString& port)
{
    QMutexLocker locker(&m_mutex);
    
    // In a real implementation, we would check if the port is in BROM mode
    // This is a placeholder
    
    return isMtkPort(port);
}

void DeviceDetector::setDetectionMode(DetectionMode mode)
{
    QMutexLocker locker(&m_mutex);
    m_detectionMode = mode;
}

void DeviceDetector::setConnectionType(ConnectionType type)
{
    QMutexLocker locker(&m_mutex);
    m_connectionType = type;
}

void DeviceDetector::setBaudRate(int baudRate)
{
    QMutexLocker locker(&m_mutex);
    m_baudRate = baudRate;
}

void DeviceDetector::setTimeout(int timeout)
{
    QMutexLocker locker(&m_mutex);
    m_timeout = timeout;
}

void DeviceDetector::setAutoReconnect(bool enable)
{
    QMutexLocker locker(&m_mutex);
    m_autoReconnect = enable;
}

QString DeviceDetector::getLastError() const
{
    QMutexLocker locker(&m_mutex);
    return m_lastError;
}

int DeviceDetector::getLastErrorCode() const
{
    QMutexLocker locker(&m_mutex);
    return m_lastErrorCode;
}

void DeviceDetector::onPortAdded(const QString& port)
{
    LOG_INFO("Port added: " + port);
    emit portAdded(port);
    
    // Check if this is a Mediatek port
    if (isMtkPort(port)) {
        m_mtkPorts[port] = true;
        
        // If auto-reconnect is enabled and we're not connected, try to connect
        if (m_autoReconnect && !m_connected) {
            QTimer::singleShot(1000, this, [this, port]() {
                connectToPort(port);
            });
        }
    }
}

void DeviceDetector::onPortRemoved(const QString& port)
{
    LOG_INFO("Port removed: " + port);
    emit portRemoved(port);
    
    // Remove from MTK ports list
    m_mtkPorts.remove(port);
    
    // If we were connected to this port, disconnect
    if (m_connectionPort == port) {
        disconnectDevice();
    }
}

void DeviceDetector::checkPorts()
{
    QMutexLocker locker(&m_mutex);
    
    QMap<QString, QSerialPortInfo> currentPorts;
    foreach (const QSerialPortInfo &portInfo, QSerialPortInfo::availablePorts()) {
        currentPorts[portInfo.portName()] = portInfo;
    }
    
    // Check for added ports
    for (auto it = currentPorts.constBegin(); it != currentPorts.constEnd(); ++it) {
        if (!m_availablePorts.contains(it.key())) {
            emit portAdded(it.key());
        }
    }
    
    // Check for removed ports
    for (auto it = m_availablePorts.constBegin(); it != m_availablePorts.constEnd(); ++it) {
        if (!currentPorts.contains(it.key())) {
            emit portRemoved(it.key());
        }
    }
    
    m_availablePorts = currentPorts;
}

void DeviceDetector::reconnectDevice()
{
    QMutexLocker locker(&m_mutex);
    
    if (m_connected) {
        disconnectDevice();
    }
    
    detectDevice();
}

bool DeviceDetector::detectOnWindows()
{
#if defined(Q_OS_WIN)
    LOG_INFO("Detecting devices on Windows");
    
    // Windows-specific detection
    // This would use SetupAPI to detect Mediatek devices
    
    // For now, try USB detection
    if (detectUsbDevices()) {
        return true;
    }
    
    // Try serial port detection
    if (detectSerialPorts()) {
        return true;
    }
    
    return false;
#else
    return false;
#endif
}

bool DeviceDetector::detectOnLinux()
{
#if defined(Q_OS_LINUX)
    LOG_INFO("Detecting devices on Linux");
    
    // Linux-specific detection
    // This would check /dev/tty* devices and USB devices
    
    // For now, try USB detection
    if (detectUsbDevices()) {
        return true;
    }
    
    // Try serial port detection
    if (detectSerialPorts()) {
        return true;
    }
    
    return false;
#else
    return false;
#endif
}

bool DeviceDetector::detectOnMac()
{
#if defined(Q_OS_MAC)
    LOG_INFO("Detecting devices on macOS");
    
    // macOS-specific detection
    // This would check /dev/cu.* devices and USB devices
    
    // For now, try USB detection
    if (detectUsbDevices()) {
        return true;
    }
    
    // Try serial port detection
    if (detectSerialPorts()) {
        return true;
    }
    
    return false;
#else
    return false;
#endif
}

bool DeviceDetector::detectUsbDevices()
{
    LOG_INFO("Detecting USB devices");
    
    // In a real implementation, we would use platform-specific APIs
    // to detect Mediatek USB devices by their VID/PID
    
    // Mediatek VID: 0x0E8D
    const uint16_t MTK_VID = 0x0E8D;
    
    // This is a placeholder for actual USB detection
    // We would enumerate USB devices and check for Mediatek VID
    
    return false;
}

bool DeviceDetector::checkUsbVendorId(uint16_t vendorId)
{
    // Mediatek vendor ID
    const uint16_t MTK_VID = 0x0E8D;
    return vendorId == MTK_VID;
}

bool DeviceDetector::checkUsbProductId(uint16_t productId)
{
    // List of known Mediatek product IDs
    const uint16_t MTK_PIDs[] = {
        0x0003, // Preloader
        0x2000, // DA (Download Agent)
        0x2001, // BROM mode
        0x2002, // Fastboot
        0x2003, // AT port
        0x2004, // Modem port
        0x2005, // ADB
        0x2006, // MTP
        0x2007, // PTP
        0x2008, // RNDIS
        0x2009, // CDC-ACM
        0x200A, // Mass Storage
        0x200B, // Audio
        0x200C, // HID
        0x200D, // VCOM
        0x200E, // MDM
        0x200F  // NMEA
    };
    
    for (uint16_t pid : MTK_PIDs) {
        if (productId == pid) {
            return true;
        }
    }
    
    return false;
}

bool DeviceDetector::detectSerialPorts()
{
    LOG_INFO("Detecting serial ports");
    
    QStringList ports = getAvailablePorts();
    
    foreach (const QString& port, ports) {
        if (testSerialPort(port, m_baudRate)) {
            m_connectionPort = port;
            m_connectionType = COM_PORT;
            m_connected = true;
            return true;
        }
    }
    
    return false;
}

bool DeviceDetector::testSerialPort(const QString& port, int baudRate)
{
    LOG_DEBUG("Testing port: " + port + " at " + QString::number(baudRate) + " baud");
    
    QSerialPort serialPort;
    serialPort.setPortName(port);
    serialPort.setBaudRate(baudRate);
    serialPort.setDataBits(QSerialPort::Data8);
    serialPort.setParity(QSerialPort::NoParity);
    serialPort.setStopBits(QSerialPort::OneStop);
    serialPort.setFlowControl(QSerialPort::NoFlowControl);
    
    if (!serialPort.open(QIODevice::ReadWrite)) {
        LOG_DEBUG("Failed to open port: " + port);
        return false;
    }
    
    // Try to send a handshake command
    // This is a placeholder for actual handshake logic
    QByteArray handshake = "AT\r\n";
    qint64 written = serialPort.write(handshake);
    
    if (written == -1) {
        LOG_DEBUG("Failed to write to port: " + port);
        serialPort.close();
        return false;
    }
    
    // Wait for response
    if (!serialPort.waitForReadyRead(m_timeout * 1000)) {
        LOG_DEBUG("No response from port: " + port);
        serialPort.close();
        return false;
    }
    
    QByteArray response = serialPort.readAll();
    serialPort.close();
    
    // Check if response indicates a Mediatek device
    // This is a placeholder for actual response parsing
    QString responseStr = QString(response).toUpper();
    if (responseStr.contains("MEDIATEK") || responseStr.contains("MTK")) {
        LOG_INFO("Mediatek device detected on port: " + port);
        return true;
    }
    
    return false;
}

bool DeviceDetector::sendHandshake()
{
    LOG_INFO("Sending handshake to device");
    
    // In a real implementation, we would send a specific handshake
    // command to the device and wait for a response
    
    // This is a placeholder
    return true;
}

bool DeviceDetector::readDeviceInfo()
{
    LOG_INFO("Reading device information");
    
    // In a real implementation, we would read various device information
    // from the connected device
    
    // This is a placeholder with dummy data
    m_deviceInfo->model = "Mediatek Device";
    m_deviceInfo->serial = "MTK1234567890";
    m_deviceInfo->hardware = "MT6765";
    m_deviceInfo->software = "Android 10";
    m_deviceInfo->chipInfo = "MT6765 Helio P35";
    m_deviceInfo->storageInfo = "64GB eMMC";
    m_deviceInfo->deviceType = MEDIATEK;
    
    return true;
}

bool DeviceDetector::validateConnection()
{
    LOG_INFO("Validating device connection");
    
    // In a real implementation, we would validate that the connection
    // is stable and the device is responsive
    
    // This is a placeholder
    return true;
}

bool DeviceDetector::detectDeviceType()
{
    LOG_INFO("Detecting device type");
    
    // In a real implementation, we would detect the specific device type
    // based on responses to various commands
    
    // This is a placeholder
    m_deviceInfo->deviceType = MEDIATEK;
    
    return true;
}

bool DeviceDetector::detectChipInfo()
{
    LOG_INFO("Detecting chip information");
    
    // In a real implementation, we would read chip information
    // from the device
    
    // This is a placeholder
    m_deviceInfo->chipInfo = "MT6765 Helio P35";
    
    return true;
}

bool DeviceDetector::detectStorageInfo()
{
    LOG_INFO("Detecting storage information");
    
    // In a real implementation, we would read storage information
    // from the device
    
    // This is a placeholder
    m_deviceInfo->storageInfo = "64GB eMMC";
    
    return true;
}

void DeviceDetector::clearDeviceInfo()
{
    m_deviceInfo->model.clear();
    m_deviceInfo->serial.clear();
    m_deviceInfo->hardware.clear();
    m_deviceInfo->software.clear();
    m_deviceInfo->chipInfo.clear();
    m_deviceInfo->storageInfo.clear();
    m_deviceInfo->port.clear();
    m_deviceInfo->connectionType = UNKNOWN;
    m_deviceInfo->deviceType = UNKNOWN_DEVICE;
}
