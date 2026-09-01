#ifndef TELEPORTFLASHFEATURE_H
#define TELEPORTFLASHFEATURE_H

#include <QObject>
#include <QString>
#include <QMap>

class TeleportFlashFeature : public QObject
{
    Q_OBJECT

public:
    explicit TeleportFlashFeature(QObject *parent = nullptr);
    ~TeleportFlashFeature();

    // Teleportation operations
    bool scanForDevices();
    bool establishTeleportLink(const QString &sourceId, const QString &targetId);
    bool teleportFlash(const QString &sourcePath, const QString &targetId);
    void closeTeleportLink();

    // Device management
    void addDevice(const QString &deviceId, const QString &deviceName);
    void removeDevice(const QString &deviceId);
    QMap<QString, QString> getDevices() const;
    QString getDeviceName(const QString &deviceId) const;

    // Teleportation statistics
    int getTeleportCount() const;
    int getSuccessCount() const;
    double getAverageTeleportTime() const;
    bool isLinkActive() const;

signals:
    void deviceScanned(const QMap<QString, QString> &devices);
    void linkEstablished(const QString &source, const QString &target);
    void teleportProgress(int percentage);
    void teleportComplete(bool success, const QString &message);
    void linkClosed();
    void teleportError(const QString &error);

public slots:
    void onScanRequest();
    void onLinkRequest(const QString &source, const QString &target);
    void onTeleportRequest(const QString &source, const QString &target);

private:
    QMap<QString, QString> m_devices;
    QString m_sourceId;
    QString m_targetId;
    bool m_linkActive;
    int m_teleportCount;
    int m_successCount;
    double m_totalTeleportTime;
    QString m_lastError;

    // Helper methods
    bool verifyDeviceCompatibility(const QString &deviceId);
    double calculateTeleportTime(const QString &source, const QString &target);
    bool validateTeleportPath(const QString &path);
};

#endif // TELEPORTFLASHFEATURE_H
