#include "TeleportFlashFeature.h"
#include <QDebug>

TeleportFlashFeature::TeleportFlashFeature(QObject *parent) :
    QObject(parent),
    m_linkActive(false),
    m_teleportCount(0),
    m_successCount(0),
    m_totalTeleportTime(0.0)
{
}

TeleportFlashFeature::~TeleportFlashFeature()
{
}

bool TeleportFlashFeature::scanForDevices()
{
    // Clear existing devices
    m_devices.clear();

    // Simulate scanning
    m_devices["DEV001"] = "Device Alpha";
    m_devices["DEV002"] = "Device Beta";
    m_devices["DEV003"] = "Device Gamma";

    emit deviceScanned(m_devices);
    return true;
}

bool TeleportFlashFeature::establishTeleportLink(const QString &sourceId, const QString &targetId)
{
    if (!m_devices.contains(sourceId) || !m_devices.contains(targetId)) {
        emit teleportError("Invalid device ID");
        return false;
    }

    if (!verifyDeviceCompatibility(sourceId) || !verifyDeviceCompatibility(targetId)) {
        emit teleportError("Devices not compatible for teleportation");
        return false;
    }

    m_sourceId = sourceId;
    m_targetId = targetId;
    m_linkActive = true;

    emit linkEstablished(sourceId, targetId);
    return true;
}

bool TeleportFlashFeature::teleportFlash(const QString &sourcePath, const QString &targetId)
{
    if (!m_linkActive) {
        emit teleportError("No active teleport link");
        return false;
    }

    if (!validateTeleportPath(sourcePath)) {
        emit teleportError("Invalid source path");
        return false;
    }

    m_teleportCount++;
    double time = calculateTeleportTime(m_sourceId, targetId);
    m_totalTeleportTime += time;

    // Simulate teleportation
    emit teleportProgress(0);

    for (int i = 0; i <= 100; i += 25) {
        emit teleportProgress(i);
    }

    emit teleportProgress(100);
    emit teleportComplete(true, "Teleportation successful!");

    m_successCount++;
    return true;
}

void TeleportFlashFeature::closeTeleportLink()
{
    m_linkActive = false;
    m_sourceId.clear();
    m_targetId.clear();
    emit linkClosed();
}

void TeleportFlashFeature::addDevice(const QString &deviceId, const QString &deviceName)
{
    m_devices[deviceId] = deviceName;
}

void TeleportFlashFeature::removeDevice(const QString &deviceId)
{
    m_devices.remove(deviceId);
}

QMap<QString, QString> TeleportFlashFeature::getDevices() const
{
    return m_devices;
}

QString TeleportFlashFeature::getDeviceName(const QString &deviceId) const
{
    return m_devices.value(deviceId, "Unknown");
}

int TeleportFlashFeature::getTeleportCount() const
{
    return m_teleportCount;
}

int TeleportFlashFeature::getSuccessCount() const
{
    return m_successCount;
}

double TeleportFlashFeature::getAverageTeleportTime() const
{
    return m_teleportCount > 0 ? m_totalTeleportTime / m_teleportCount : 0.0;
}

bool TeleportFlashFeature::isLinkActive() const
{
    return m_linkActive;
}

void TeleportFlashFeature::onScanRequest()
{
    scanForDevices();
}

void TeleportFlashFeature::onLinkRequest(const QString &source, const QString &target)
{
    establishTeleportLink(source, target);
}

void TeleportFlashFeature::onTeleportRequest(const QString &source, const QString &target)
{
    teleportFlash(source, target);
}

bool TeleportFlashFeature::verifyDeviceCompatibility(const QString &deviceId)
{
    // All devices are compatible in this simulation
    return m_devices.contains(deviceId);
}

double TeleportFlashFeature::calculateTeleportTime(const QString &source, const QString &target)
{
    // Simulate time based on device IDs
    return 0.5 + (qAbs(source.hash() - target.hash()) % 100) * 0.01;
}

bool TeleportFlashFeature::validateTeleportPath(const QString &path)
{
    return !path.isEmpty();
}
