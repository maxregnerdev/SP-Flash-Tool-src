#include "FlashEngine.h"
#include "DeviceDetector.h"
#include "ScatterParser.h"
#include "MemoryManager.h"
#include "FlashOperation.h"
#include "PartitionManager.h"
#include "BootloaderHandler.h"
#include "../Utils/Logger.h"
#include "../Utils/SystemInfo.h"
#include <QThread>
#include <QMutexLocker>
#include <QElapsedTimer>

FlashEngine* FlashEngine::s_instance = nullptr;

FlashEngine::FlashEngine(QObject *parent) :
    QObject(parent),
    m_deviceDetector(std::make_unique<DeviceDetector>(this)),
    m_scatterParser(std::make_unique<ScatterParser>(this)),
    m_memoryManager(std::make_unique<MemoryManager>(this)),
    m_flashOperation(std::make_unique<FlashOperation>(this)),
    m_partitionManager(std::make_unique<PartitionManager>(this)),
    m_bootloaderHandler(std::make_unique<BootloaderHandler>(this)),
    m_connected(false),
    m_flashing(false),
    m_inBootloaderMode(false),
    m_flashProgress(0),
    m_timeout(30),
    m_retryCount(3),
    m_verifyAfterWrite(true),
    m_autoReboot(true),
    m_baudRate(921600),
    m_connectionType("USB"),
    m_lastErrorCode(0)
{
    setupConnections();
    LOG_INFO("FlashEngine initialized");
}

FlashEngine::~FlashEngine()
{
    if (m_flashing) {
        stopFlash();
    }
    disconnectDevice();
    cleanupFlashResources();
    LOG_INFO("FlashEngine destroyed");
}

void FlashEngine::initialize()
{
    if (!s_instance) {
        s_instance = new FlashEngine();
    }
}

FlashEngine* FlashEngine::instance()
{
    return s_instance;
}

void FlashEngine::cleanup()
{
    if (s_instance) {
        delete s_instance;
        s_instance = nullptr;
    }
}

void FlashEngine::setupConnections()
{
    connect(m_deviceDetector.get(), &DeviceDetector::deviceConnected, 
            this, &FlashEngine::onDeviceConnected);
    connect(m_deviceDetector.get(), &DeviceDetector::deviceDisconnected, 
            this, &FlashEngine::onDeviceDisconnected);
    connect(m_flashOperation.get(), &FlashOperation::progressUpdated, 
            this, &FlashEngine::onProgressUpdated);
    connect(m_flashOperation.get(), &FlashOperation::operationStarted, 
            this, &FlashEngine::onFlashOperationStarted);
    connect(m_flashOperation.get(), &FlashOperation::operationCompleted, 
            this, &FlashEngine::onFlashOperationCompleted);
}

bool FlashEngine::connectDevice(const QString& port)
{
    QMutexLocker locker(&m_mutex);
    
    if (m_connected) {
        LOG_WARNING("Already connected to a device");
        m_lastError = "Already connected to a device";
        m_lastErrorCode = -1;
        return false;
    }

    if (port.isEmpty()) {
        // Auto-detect device
        if (!m_deviceDetector->detectDevice()) {
            m_lastError = m_deviceDetector->getLastError();
            m_lastErrorCode = m_deviceDetector->getLastErrorCode();
            LOG_ERROR("Device detection failed: " + m_lastError);
            return false;
        }
    } else {
        // Connect to specific port
        if (!m_deviceDetector->connectToPort(port)) {
            m_lastError = m_deviceDetector->getLastError();
            m_lastErrorCode = m_deviceDetector->getLastErrorCode();
            LOG_ERROR("Connection to port failed: " + port);
            return false;
        }
    }

    m_connected = true;
    m_connectedDeviceInfo = m_deviceDetector->getDeviceInfo();
    m_inBootloaderMode = false;
    
    LOG_INFO("Device connected: " + m_connectedDeviceInfo);
    emit deviceConnected(m_connectedDeviceInfo);
    
    return true;
}

bool FlashEngine::disconnectDevice()
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        LOG_WARNING("No device connected");
        return false;
    }

    if (m_flashing) {
        stopFlash();
    }

    if (m_inBootloaderMode) {
        exitBootloaderMode();
    }

    bool success = m_deviceDetector->disconnectDevice();
    
    if (success) {
        m_connected = false;
        m_connectedDeviceInfo.clear();
        m_inBootloaderMode = false;
        
        LOG_INFO("Device disconnected");
        emit deviceDisconnected();
    } else {
        m_lastError = m_deviceDetector->getLastError();
        m_lastErrorCode = m_deviceDetector->getLastErrorCode();
        LOG_ERROR("Disconnection failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::isConnected() const
{
    QMutexLocker locker(&m_mutex);
    return m_connected;
}

QString FlashEngine::getConnectedDeviceInfo() const
{
    QMutexLocker locker(&m_mutex);
    return m_connectedDeviceInfo;
}

bool FlashEngine::startFlash(const QString& scatterFile, FlashMode mode, FlashSpeed speed)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        LOG_ERROR("Cannot start flash: No device connected");
        return false;
    }

    if (m_flashing) {
        m_lastError = "Flash operation already in progress";
        m_lastErrorCode = -3;
        LOG_WARNING("Flash already in progress");
        return false;
    }

    if (!validateScatterFile(scatterFile)) {
        m_lastError = "Invalid scatter file: " + scatterFile;
        m_lastErrorCode = -4;
        LOG_ERROR("Invalid scatter file");
        return false;
    }

    if (!initializeFlashParameters()) {
        m_lastError = "Failed to initialize flash parameters";
        m_lastErrorCode = -5;
        LOG_ERROR("Failed to initialize flash parameters");
        return false;
    }

    m_currentScatterFile = scatterFile;
    m_flashing = true;
    m_flashProgress = 0;
    
    // Move flash operation to thread
    m_flashOperation->setScatterFile(scatterFile);
    m_flashOperation->setMode(static_cast<int>(mode));
    m_flashOperation->setSpeed(static_cast<int>(speed));
    m_flashOperation->setVerifyAfterWrite(m_verifyAfterWrite);
    m_flashOperation->setAutoReboot(m_autoReboot);
    
    // Start flashing in thread
    QFuture<bool> future = QtConcurrent::run([this]() {
        return m_flashOperation->execute();
    });

    LOG_INFO("Flash started with scatter file: " + scatterFile);
    emit flashStatus("Starting flash operation...");
    
    return true;
}

bool FlashEngine::stopFlash()
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_flashing) {
        LOG_WARNING("No flash operation in progress");
        return false;
    }

    bool success = m_flashOperation->stop();
    
    if (success) {
        m_flashing = false;
        m_flashProgress = 0;
        cleanupFlashResources();
        LOG_INFO("Flash operation stopped");
        emit flashStatus("Flash operation stopped");
    } else {
        m_lastError = "Failed to stop flash operation";
        m_lastErrorCode = -6;
        LOG_ERROR("Failed to stop flash operation");
    }

    return success;
}

bool FlashEngine::isFlashing() const
{
    QMutexLocker locker(&m_mutex);
    return m_flashing;
}

int FlashEngine::getFlashProgress() const
{
    QMutexLocker locker(&m_mutex);
    return m_flashProgress;
}

bool FlashEngine::readMemory(quint64 address, quint64 size, QByteArray& data)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    bool success = m_memoryManager->readMemory(address, size, data);
    
    if (!success) {
        m_lastError = m_memoryManager->getLastError();
        m_lastErrorCode = m_memoryManager->getLastErrorCode();
        LOG_ERROR("Memory read failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::writeMemory(quint64 address, const QByteArray& data)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    bool success = m_memoryManager->writeMemory(address, data);
    
    if (!success) {
        m_lastError = m_memoryManager->getLastError();
        m_lastErrorCode = m_memoryManager->getLastErrorCode();
        LOG_ERROR("Memory write failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::eraseMemory(quint64 address, quint64 size)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    bool success = m_memoryManager->eraseMemory(address, size);
    
    if (!success) {
        m_lastError = m_memoryManager->getLastError();
        m_lastErrorCode = m_memoryManager->getLastErrorCode();
        LOG_ERROR("Memory erase failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::formatPartition(const QString& partitionName)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    bool success = m_partitionManager->formatPartition(partitionName);
    
    if (!success) {
        m_lastError = m_partitionManager->getLastError();
        m_lastErrorCode = m_partitionManager->getLastErrorCode();
        LOG_ERROR("Partition format failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::readPartition(const QString& partitionName, QByteArray& data)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    bool success = m_partitionManager->readPartition(partitionName, data);
    
    if (!success) {
        m_lastError = m_partitionManager->getLastError();
        m_lastErrorCode = m_partitionManager->getLastErrorCode();
        LOG_ERROR("Partition read failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::writePartition(const QString& partitionName, const QByteArray& data)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    bool success = m_partitionManager->writePartition(partitionName, data);
    
    if (!success) {
        m_lastError = m_partitionManager->getLastError();
        m_lastErrorCode = m_partitionManager->getLastErrorCode();
        LOG_ERROR("Partition write failed: " + m_lastError);
    }

    return success;
}

QVector<QString> FlashEngine::getPartitionList() const
{
    QMutexLocker locker(&m_mutex);
    return m_partitionManager->getPartitionList();
}

bool FlashEngine::enterBootloaderMode()
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    if (m_inBootloaderMode) {
        LOG_WARNING("Already in bootloader mode");
        return true;
    }

    bool success = m_bootloaderHandler->enterBootloaderMode();
    
    if (success) {
        m_inBootloaderMode = true;
        LOG_INFO("Entered bootloader mode");
    } else {
        m_lastError = m_bootloaderHandler->getLastError();
        m_lastErrorCode = m_bootloaderHandler->getLastErrorCode();
        LOG_ERROR("Failed to enter bootloader mode: " + m_lastError);
    }

    return success;
}

bool FlashEngine::exitBootloaderMode()
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    if (!m_inBootloaderMode) {
        LOG_WARNING("Not in bootloader mode");
        return true;
    }

    bool success = m_bootloaderHandler->exitBootloaderMode();
    
    if (success) {
        m_inBootloaderMode = false;
        LOG_INFO("Exited bootloader mode");
    } else {
        m_lastError = m_bootloaderHandler->getLastError();
        m_lastErrorCode = m_bootloaderHandler->getLastErrorCode();
        LOG_ERROR("Failed to exit bootloader mode: " + m_lastError);
    }

    return success;
}

bool FlashEngine::isInBootloaderMode() const
{
    QMutexLocker locker(&m_mutex);
    return m_inBootloaderMode;
}

QString FlashEngine::getBootloaderInfo() const
{
    QMutexLocker locker(&m_mutex);
    return m_bootloaderHandler->getBootloaderInfo();
}

bool FlashEngine::preloaderFlash(const QString& preloaderFile)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    if (!supportsPreloaderFlash()) {
        m_lastError = "Device does not support preloader flashing";
        m_lastErrorCode = -7;
        return false;
    }

    bool success = m_bootloaderHandler->flashPreloader(preloaderFile);
    
    if (!success) {
        m_lastError = m_bootloaderHandler->getLastError();
        m_lastErrorCode = m_bootloaderHandler->getLastErrorCode();
        LOG_ERROR("Preloader flash failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::secureBootEnable(bool enable)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    if (!supportsSecureBoot()) {
        m_lastError = "Device does not support secure boot";
        m_lastErrorCode = -8;
        return false;
    }

    bool success = m_bootloaderHandler->setSecureBoot(enable);
    
    if (!success) {
        m_lastError = m_bootloaderHandler->getLastError();
        m_lastErrorCode = m_bootloaderHandler->getLastErrorCode();
        LOG_ERROR("Secure boot operation failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::verifyChecksum(const QString& filePath)
{
    QMutexLocker locker(&m_mutex);
    
    // Checksum verification logic
    bool success = m_scatterParser->verifyChecksum(filePath);
    
    if (!success) {
        m_lastError = m_scatterParser->getLastError();
        m_lastErrorCode = m_scatterParser->getLastErrorCode();
        LOG_ERROR("Checksum verification failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::bypassSecurity(bool enable)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    // Security bypass logic
    bool success = m_bootloaderHandler->bypassSecurity(enable);
    
    if (!success) {
        m_lastError = m_bootloaderHandler->getLastError();
        m_lastErrorCode = m_bootloaderHandler->getLastErrorCode();
        LOG_ERROR("Security bypass failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::factoryReset()
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    bool success = m_flashOperation->factoryReset();
    
    if (!success) {
        m_lastError = m_flashOperation->getLastError();
        m_lastErrorCode = m_flashOperation->getLastErrorCode();
        LOG_ERROR("Factory reset failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::hardReset()
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    bool success = m_flashOperation->hardReset();
    
    if (!success) {
        m_lastError = m_flashOperation->getLastError();
        m_lastErrorCode = m_flashOperation->getLastErrorCode();
        LOG_ERROR("Hard reset failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::readOTP(quint32 address, quint32 size, QByteArray& data)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    if (!supportsOTP()) {
        m_lastError = "Device does not support OTP operations";
        m_lastErrorCode = -9;
        return false;
    }

    bool success = m_memoryManager->readOTP(address, size, data);
    
    if (!success) {
        m_lastError = m_memoryManager->getLastError();
        m_lastErrorCode = m_memoryManager->getLastErrorCode();
        LOG_ERROR("OTP read failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::writeOTP(quint32 address, const QByteArray& data)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    if (!supportsOTP()) {
        m_lastError = "Device does not support OTP operations";
        m_lastErrorCode = -9;
        return false;
    }

    bool success = m_memoryManager->writeOTP(address, data);
    
    if (!success) {
        m_lastError = m_memoryManager->getLastError();
        m_lastErrorCode = m_memoryManager->getLastErrorCode();
        LOG_ERROR("OTP write failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::lockOTP(quint32 address, quint32 size)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    if (!supportsOTP()) {
        m_lastError = "Device does not support OTP operations";
        m_lastErrorCode = -9;
        return false;
    }

    bool success = m_memoryManager->lockOTP(address, size);
    
    if (!success) {
        m_lastError = m_memoryManager->getLastError();
        m_lastErrorCode = m_memoryManager->getLastErrorCode();
        LOG_ERROR("OTP lock failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::startBatchFlash(const QStringList& scatterFiles)
{
    QMutexLocker locker(&m_mutex);
    
    if (!m_connected) {
        m_lastError = "No device connected";
        m_lastErrorCode = -2;
        return false;
    }

    if (!supportsBatchFlash()) {
        m_lastError = "Device does not support batch flashing";
        m_lastErrorCode = -10;
        return false;
    }

    bool success = m_flashOperation->startBatchFlash(scatterFiles);
    
    if (!success) {
        m_lastError = m_flashOperation->getLastError();
        m_lastErrorCode = m_flashOperation->getLastErrorCode();
        LOG_ERROR("Batch flash failed: " + m_lastError);
    }

    return success;
}

bool FlashEngine::stopBatchFlash()
{
    QMutexLocker locker(&m_mutex);
    return m_flashOperation->stopBatchFlash();
}

int FlashEngine::getBatchProgress() const
{
    QMutexLocker locker(&m_mutex);
    return m_flashOperation->getBatchProgress();
}

int FlashEngine::getBatchTotal() const
{
    QMutexLocker locker(&m_mutex);
    return m_flashOperation->getBatchTotal();
}

int FlashEngine::getBatchCurrent() const
{
    QMutexLocker locker(&m_mutex);
    return m_flashOperation->getBatchCurrent();
}

void FlashEngine::setTimeout(int timeout) { m_timeout = timeout; }
void FlashEngine::setRetryCount(int retries) { m_retryCount = retries; }
void FlashEngine::setVerifyAfterWrite(bool verify) { m_verifyAfterWrite = verify; }
void FlashEngine::setAutoReboot(bool autoReboot) { m_autoReboot = autoReboot; }
void FlashEngine::setBaudRate(int baudRate) { m_baudRate = baudRate; }
void FlashEngine::setConnectionType(const QString& type) { m_connectionType = type; }

QString FlashEngine::getDeviceModel() const { return m_deviceDetector->getDeviceModel(); }
QString FlashEngine::getDeviceSerial() const { return m_deviceDetector->getDeviceSerial(); }
QString FlashEngine::getDeviceHardware() const { return m_deviceDetector->getDeviceHardware(); }
QString FlashEngine::getDeviceSoftware() const { return m_deviceDetector->getDeviceSoftware(); }
QString FlashEngine::getDeviceChipInfo() const { return m_deviceDetector->getDeviceChipInfo(); }
QString FlashEngine::getDeviceStorageInfo() const { return m_deviceDetector->getDeviceStorageInfo(); }

bool FlashEngine::supportsPreloaderFlash() const { return m_bootloaderHandler->supportsPreloaderFlash(); }
bool FlashEngine::supportsSecureBoot() const { return m_bootloaderHandler->supportsSecureBoot(); }
bool FlashEngine::supportsOTP() const { return m_memoryManager->supportsOTP(); }
bool FlashEngine::supportsBatchFlash() const { return m_flashOperation->supportsBatchFlash(); }
bool FlashEngine::supportsMemoryTest() const { return m_memoryManager->supportsMemoryTest(); }
bool FlashEngine::supportsHardwareInfo() const { return m_deviceDetector->supportsHardwareInfo(); }

QString FlashEngine::getLastError() const { return m_lastError; }
int FlashEngine::getLastErrorCode() const { return m_lastErrorCode; }

void FlashEngine::onDeviceConnected(const QString& port)
{
    m_connected = true;
    m_connectedDeviceInfo = port;
    emit deviceConnected(port);
}

void FlashEngine::onDeviceDisconnected()
{
    m_connected = false;
    m_connectedDeviceInfo.clear();
    emit deviceDisconnected();
}

void FlashEngine::onFlashOperationStarted()
{
    m_flashing = true;
    emit flashStatus("Flash operation started");
}

void FlashEngine::onFlashOperationCompleted(bool success)
{
    m_flashing = false;
    m_flashProgress = 100;
    cleanupFlashResources();
    emit flashCompleted(success, success ? "Flash completed successfully" : "Flash failed");
}

void FlashEngine::onProgressUpdated(int percent)
{
    m_flashProgress = percent;
    emit flashProgress(percent);
    emit flashStatus("Progress: " + QString::number(percent) + "%");
}

bool FlashEngine::validateScatterFile(const QString& filePath)
{
    if (filePath.isEmpty()) {
        return false;
    }

    QFile file(filePath);
    if (!file.exists()) {
        m_lastError = "Scatter file does not exist";
        return false;
    }

    return m_scatterParser->load(filePath);
}

bool FlashEngine::validateDeviceConnection()
{
    if (!m_connected) {
        m_lastError = "No device connected";
        return false;
    }

    if (!m_deviceDetector->isDeviceResponsive()) {
        m_lastError = "Device is not responsive";
        return false;
    }

    return true;
}

bool FlashEngine::initializeFlashParameters()
{
    // Initialize flash parameters based on current settings
    m_flashOperation->setTimeout(m_timeout);
    m_flashOperation->setRetryCount(m_retryCount);
    m_flashOperation->setBaudRate(m_baudRate);
    m_flashOperation->setConnectionType(m_connectionType);
    
    return true;
}

bool FlashEngine::cleanupFlashResources()
{
    // Cleanup any resources used during flashing
    m_currentScatterFile.clear();
    return true;
}
