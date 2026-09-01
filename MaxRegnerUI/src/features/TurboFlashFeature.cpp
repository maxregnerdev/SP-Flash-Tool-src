#include "TurboFlashFeature.h"
#include <QDebug>
#include <cmath>

TurboFlashFeature::TurboFlashFeature(QObject *parent) :
    QObject(parent),
    m_speedMultiplier(1.0),
    m_flashCount(0),
    m_successCount(0),
    m_totalSpeed(0.0),
    m_isRunning(false)
{
}

TurboFlashFeature::~TurboFlashFeature()
{
}

bool TurboFlashFeature::startTurboFlash(const QString &firmwarePath, int deviceCount)
{
    if (m_isRunning) {
        m_lastError = "Turbo flash already in progress";
        emit errorOccurred(m_lastError);
        return false;
    }

    if (firmwarePath.isEmpty()) {
        m_lastError = "Firmware path cannot be empty";
        emit errorOccurred(m_lastError);
        return false;
    }

    m_isRunning = true;
    double optimalSpeed = calculateOptimalSpeed(deviceCount);
    m_speedMultiplier = optimalSpeed;

    emit deviceConnected(deviceCount);
    emit speedChanged(m_speedMultiplier);

    // Simulate progress
    for (int i = 0; i <= 100; i += 10) {
        emit progressUpdated(i);
        // In real implementation, this would be async
    }

    m_flashCount++;
    m_successCount++;
    m_totalSpeed += m_speedMultiplier * 100;

    logFlashOperation(true, m_speedMultiplier * 100);

    m_isRunning = false;
    emit flashCompleted(true, "Turbo flash completed successfully!");
    emit speedChanged(0);

    return true;
}

void TurboFlashFeature::stopTurboFlash()
{
    m_isRunning = false;
    emit flashCompleted(false, "Turbo flash stopped by user");
}

void TurboFlashFeature::setSpeedMultiplier(double multiplier)
{
    m_speedMultiplier = qMax(0.1, qMin(multiplier, 10.0));
    emit speedChanged(m_speedMultiplier);
}

double TurboFlashFeature::getSpeedMultiplier() const
{
    return m_speedMultiplier;
}

int TurboFlashFeature::getFlashCount() const
{
    return m_flashCount;
}

int TurboFlashFeature::getSuccessCount() const
{
    return m_successCount;
}

double TurboFlashFeature::getAverageSpeed() const
{
    return m_flashCount > 0 ? m_totalSpeed / m_flashCount : 0.0;
}

QString TurboFlashFeature::getLastError() const
{
    return m_lastError;
}

void TurboFlashFeature::onDeviceConnected()
{
    // Handle device connection
}

void TurboFlashFeature::onFlashProgress(int value)
{
    emit progressUpdated(value);
}

void TurboFlashFeature::onFlashComplete(bool success)
{
    logFlashOperation(success, m_speedMultiplier * 100);
    emit flashCompleted(success, success ? "Flash completed" : "Flash failed");
}

double TurboFlashFeature::calculateOptimalSpeed(int deviceCount)
{
    // Base speed with device count scaling
    double baseSpeed = 2.0;
    double deviceFactor = 1.0 + (0.5 * log2(deviceCount + 1));
    return baseSpeed * deviceFactor * m_speedMultiplier;
}

void TurboFlashFeature::logFlashOperation(bool success, double speed)
{
    m_speedHistory.append(speed);
    if (m_speedHistory.size() > 100) {
        m_speedHistory.removeFirst();
    }
    qDebug() << "TurboFlash:" << (success ? "SUCCESS" : "FAIL") << "Speed:" << speed;
}
