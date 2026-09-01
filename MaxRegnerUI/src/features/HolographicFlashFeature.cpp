#include "HolographicFlashFeature.h"
#include <QDebug>

HolographicFlashFeature::HolographicFlashFeature(QObject *parent) :
    QObject(parent),
    m_resolution(RES_8K),
    m_customResolution(3840, 2160),
    m_qualityLevel(80),
    m_hologramCount(0),
    m_projectionStrength(0.0),
    m_hologramActive(false)
{
}

HolographicFlashFeature::~HolographicFlashFeature()
{
}

bool HolographicFlashFeature::createHologram(const QString &firmwarePath, const QSize &resolution)
{
    if (firmwarePath.isEmpty()) {
        emit projectionError("Firmware path cannot be empty");
        return false;
    }

    if (!validateHologramData(firmwarePath)) {
        emit projectionError("Invalid hologram data");
        return false;
    }

    m_currentHologramPath = firmwarePath;
    m_customResolution = resolution;
    m_hologramCount++;
    m_hologramActive = true;
    m_projectionStrength = calculateProjectionStrength(m_qualityLevel);

    emit hologramCreated(resolution);
    return true;
}

bool HolographicFlashFeature::projectHologram(const QString &deviceId)
{
    if (deviceId.isEmpty()) {
        emit projectionError("Device ID cannot be empty");
        return false;
    }

    if (!m_hologramActive) {
        emit projectionError("No hologram created");
        return false;
    }

    emit hologramProjected(deviceId);
    return true;
}

bool HolographicFlashFeature::holographicFlash(const QString &deviceId, const QSize &resolution)
{
    if (!createHologram(m_currentHologramPath, resolution)) {
        return false;
    }

    if (!projectHologram(deviceId)) {
        return false;
    }

    // Simulate holographic flashing
    emit holographicFlashProgress(0);

    for (int i = 0; i <= 100; i += 15) {
        emit holographicFlashProgress(i);
    }

    emit holographicFlashProgress(100);
    emit holographicFlashComplete(true);

    return true;
}

void HolographicFlashFeature::clearHologram()
{
    m_hologramActive = false;
    m_currentHologramPath.clear();
    emit hologramCleared();
}

void HolographicFlashFeature::setResolution(Resolution resolution)
{
    m_resolution = resolution;
}

HolographicFlashFeature::Resolution HolographicFlashFeature::getResolution() const
{
    return m_resolution;
}

QSize HolographicFlashFeature::getResolutionSize() const
{
    return resolutionToSize(m_resolution);
}

int HolographicFlashFeature::getHologramCount() const
{
    return m_hologramCount;
}

double HolographicFlashFeature::getProjectionStrength() const
{
    return m_projectionStrength;
}

bool HolographicFlashFeature::isHologramActive() const
{
    return m_hologramActive;
}

void HolographicFlashFeature::setQualityLevel(int level)
{
    m_qualityLevel = qBound(1, level, 100);
    m_projectionStrength = calculateProjectionStrength(m_qualityLevel);
}

int HolographicFlashFeature::getQualityLevel() const
{
    return m_qualityLevel;
}

void HolographicFlashFeature::onCreateHologram(const QString &path, const QSize &size)
{
    createHologram(path, size);
}

void HolographicFlashFeature::onProjectHologram(const QString &deviceId)
{
    projectHologram(deviceId);
}

void HolographicFlashFeature::onQualityChange(int level)
{
    setQualityLevel(level);
}

QSize HolographicFlashFeature::resolutionToSize(Resolution res)
{
    switch (res) {
    case RES_4K:
        return QSize(3840, 2160);
    case RES_8K:
        return QSize(7680, 4320);
    case RES_16K:
        return QSize(15360, 8640);
    case RES_CUSTOM:
        return m_customResolution;
    default:
        return QSize(3840, 2160);
    }
}

double HolographicFlashFeature::calculateProjectionStrength(int quality)
{
    // Higher quality = stronger projection
    return quality * 0.01 * 100.0;
}

bool HolographicFlashFeature::validateHologramData(const QString &path)
{
    // In real implementation, validate the firmware can be converted to hologram
    return !path.isEmpty();
}
