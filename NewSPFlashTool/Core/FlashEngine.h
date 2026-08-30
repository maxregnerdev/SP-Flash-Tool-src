#ifndef FLASHENGINE_H
#define FLASHENGINE_H

#include <QObject>
#include <QThread>
#include <QMutex>
#include <QWaitCondition>
#include <QMap>
#include <QVector>
#include <memory>

class DeviceDetector;
class ScatterParser;
class MemoryManager;
class FlashOperation;
class PartitionManager;
class BootloaderHandler;

class FlashProgress;
class FlashResult;

class FlashEngine : public QObject
{
    Q_OBJECT

public:
    explicit FlashEngine(QObject *parent = nullptr);
    ~FlashEngine() override;

    // Initialization
    static void initialize();
    static FlashEngine* instance();
    static void cleanup();

    // Device operations
    bool connectDevice(const QString& port = QString());
    bool disconnectDevice();
    bool isConnected() const;
    QString getConnectedDeviceInfo() const;

    // Flashing operations
    enum FlashMode {
        DownloadOnly,
        FirmwareUpgrade,
        FormatAllDownload,
        WipeData,
        CustomFlash
    };

    enum FlashSpeed {
        LowSpeed,
        NormalSpeed,
        HighSpeed,
        UltraSpeed,
        AutoSpeed
    };

    bool startFlash(const QString& scatterFile, FlashMode mode = DownloadOnly, 
                   FlashSpeed speed = AutoSpeed);
    bool stopFlash();
    bool isFlashing() const;
    int getFlashProgress() const;

    // Memory operations
    bool readMemory(quint64 address, quint64 size, QByteArray& data);
    bool writeMemory(quint64 address, const QByteArray& data);
    bool eraseMemory(quint64 address, quint64 size);

    // Partition operations
    bool formatPartition(const QString& partitionName);
    bool readPartition(const QString& partitionName, QByteArray& data);
    bool writePartition(const QString& partitionName, const QByteArray& data);
    QVector<QString> getPartitionList() const;

    // Bootloader operations
    bool enterBootloaderMode();
    bool exitBootloaderMode();
    bool isInBootloaderMode() const;
    QString getBootloaderInfo() const;

    // Advanced operations
    bool preloaderFlash(const QString& preloaderFile);
    bool secureBootEnable(bool enable);
    bool verifyChecksum(const QString& filePath);
    bool bypassSecurity(bool enable);
    bool factoryReset();
    bool hardReset();

    // OTP operations
    bool readOTP(quint32 address, quint32 size, QByteArray& data);
    bool writeOTP(quint32 address, const QByteArray& data);
    bool lockOTP(quint32 address, quint32 size);

    // Batch operations
    bool startBatchFlash(const QStringList& scatterFiles);
    bool stopBatchFlash();
    int getBatchProgress() const;
    int getBatchTotal() const;
    int getBatchCurrent() const;

    // Settings
    void setTimeout(int timeout);
    void setRetryCount(int retries);
    void setVerifyAfterWrite(bool verify);
    void setAutoReboot(bool autoReboot);
    void setBaudRate(int baudRate);
    void setConnectionType(const QString& type);

    // Information
    QString getDeviceModel() const;
    QString getDeviceSerial() const;
    QString getDeviceHardware() const;
    QString getDeviceSoftware() const;
    QString getDeviceChipInfo() const;
    QString getDeviceStorageInfo() const;

    // Capabilities
    bool supportsPreloaderFlash() const;
    bool supportsSecureBoot() const;
    bool supportsOTP() const;
    bool supportsBatchFlash() const;
    bool supportsMemoryTest() const;
    bool supportsHardwareInfo() const;

    // Error handling
    QString getLastError() const;
    int getLastErrorCode() const;

signals:
    void deviceConnected(const QString& deviceInfo);
    void deviceDisconnected();
    void flashProgress(int percent);
    void flashStatus(const QString& status);
    void flashCompleted(bool success, const QString& message);
    void memoryReadProgress(int percent);
    void memoryWriteProgress(int percent);
    void errorOccurred(int code, const QString& message);
    void logMessage(const QString& message);
    void deviceInfoUpdated(const QString& info);

public slots:
    void onDeviceConnected(const QString& port);
    void onDeviceDisconnected();
    void onFlashOperationStarted();
    void onFlashOperationCompleted(bool success);
    void onProgressUpdated(int percent);

private:
    // Internal methods
    void setupConnections();
    bool validateScatterFile(const QString& filePath);
    bool validateDeviceConnection();
    bool initializeFlashParameters();
    bool cleanupFlashResources();

    // Components
    std::unique_ptr<DeviceDetector> m_deviceDetector;
    std::unique_ptr<ScatterParser> m_scatterParser;
    std::unique_ptr<MemoryManager> m_memoryManager;
    std::unique_ptr<FlashOperation> m_flashOperation;
    std::unique_ptr<PartitionManager> m_partitionManager;
    std::unique_ptr<BootloaderHandler> m_bootloaderHandler;

    // State
    bool m_connected;
    bool m_flashing;
    bool m_inBootloaderMode;
    int m_flashProgress;
    int m_timeout;
    int m_retryCount;
    bool m_verifyAfterWrite;
    bool m_autoReboot;
    int m_baudRate;
    QString m_connectionType;
    QString m_lastError;
    int m_lastErrorCode;
    QString m_connectedDeviceInfo;
    QString m_currentScatterFile;

    // Threading
    QThread m_flashThread;
    mutable QMutex m_mutex;
    QWaitCondition m_waitCondition;

    // Static instance
    static FlashEngine* s_instance;
};

#endif // FLASHENGINE_H
