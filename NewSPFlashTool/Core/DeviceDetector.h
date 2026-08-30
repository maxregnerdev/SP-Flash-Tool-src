#ifndef DEVICEDETECTOR_H
#define DEVICEDETECTOR_H

#include <QObject>
#include <QThread>
#include <QMutex>
#include <QMap>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <memory>

class DeviceInfo;

class DeviceDetector : public QObject
{
    Q_OBJECT

public:
    explicit DeviceDetector(QObject *parent = nullptr);
    ~DeviceDetector() override;

    // Device detection
    bool detectDevice();
    bool connectToPort(const QString& port);
    bool disconnectDevice();
    bool isDeviceConnected() const;
    bool isDeviceResponsive() const;

    // Device information
    QString getDeviceInfo() const;
    QString getDeviceModel() const;
    QString getDeviceSerial() const;
    QString getDeviceHardware() const;
    QString getDeviceSoftware() const;
    QString getDeviceChipInfo() const;
    QString getDeviceStorageInfo() const;
    QString getConnectionPort() const;

    // Connection types
    enum ConnectionType {
        USB,
        UART,
        COM_PORT,
        NETWORK,
        UNKNOWN
    };

    // Device types
    enum DeviceType {
        MEDIATEK,
        SPREADTRUM,
        QUALCOMM,
        UNKNOWN_DEVICE
    };

    // Detection modes
    enum DetectionMode {
        AUTO,
        MANUAL,
        FORCE_USB,
        FORCE_UART
    };

    // Capabilities
    bool supportsHardwareInfo() const;
    bool supportsFastBoot() const;
    bool supportsPreloaderMode() const;
    bool supportsBromMode() const;

    // Advanced detection
    bool detectPreloaderPort();
    bool detectBromPort();
    bool detectFastbootPort();
    bool detectMtkDaPort();

    // Port operations
    QStringList getAvailablePorts();
    QStringList getMtkPorts();
    bool isMtkPort(const QString& port);
    bool isPreloaderPort(const QString& port);
    bool isBromPort(const QString& port);

    // Settings
    void setDetectionMode(DetectionMode mode);
    void setConnectionType(ConnectionType type);
    void setBaudRate(int baudRate);
    void setTimeout(int timeout);
    void setAutoReconnect(bool enable);

    // Error handling
    QString getLastError() const;
    int getLastErrorCode() const;

signals:
    void deviceConnected(const QString& port);
    void deviceDisconnected();
    void deviceDetected(const QString& deviceInfo);
    void detectionFailed(const QString& error);
    void portAdded(const QString& port);
    void portRemoved(const QString& port);

public slots:
    void onPortAdded(const QString& port);
    void onPortRemoved(const QString& port);
    void checkPorts();
    void reconnectDevice();

private:
    // Internal methods
    void setupConnections();
    void clearDeviceInfo();
    bool sendHandshake();
    bool readDeviceInfo();
    bool validateConnection();
    bool detectDeviceType();
    bool detectChipInfo();
    bool detectStorageInfo();

    // Platform-specific detection
    bool detectOnWindows();
    bool detectOnLinux();
    bool detectOnMac();

    // USB detection
    bool detectUsbDevices();
    bool checkUsbVendorId(uint16_t vendorId);
    bool checkUsbProductId(uint16_t productId);

    // Serial port detection
    bool detectSerialPorts();
    bool testSerialPort(const QString& port, int baudRate);

    // Device info
    std::unique_ptr<DeviceInfo> m_deviceInfo;

    // State
    bool m_connected;
    bool m_responsive;
    QString m_connectionPort;
    QString m_deviceModel;
    QString m_deviceSerial;
    QString m_deviceHardware;
    QString m_deviceSoftware;
    QString m_deviceChipInfo;
    QString m_deviceStorageInfo;

    // Settings
    ConnectionType m_connectionType;
    DetectionMode m_detectionMode;
    int m_baudRate;
    int m_timeout;
    bool m_autoReconnect;

    // Error handling
    QString m_lastError;
    int m_lastErrorCode;

    // Threading
    mutable QMutex m_mutex;
    QThread m_detectionThread;

    // Port monitoring
    QMap<QString, QSerialPortInfo> m_availablePorts;
    QMap<QString, bool> m_mtkPorts;
};

#endif // DEVICEDETECTOR_H
