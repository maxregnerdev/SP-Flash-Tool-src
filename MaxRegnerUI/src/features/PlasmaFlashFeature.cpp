#include "PlasmaFlashFeature.h"
#include <QDebug>
#include <cmath>

PlasmaFlashFeature::PlasmaFlashFeature(QObject *parent) :
    QObject(parent),
    m_powerLevel(50),
    m_energyEfficiency(0.0),
    m_transferRate(0.0),
    m_plasmaActive(false),
    m_safetySystemsOk(true),
    m_ignitionCount(0)
{
    m_safetyStatus = "OK";
    m_energyEfficiency = calculateEnergyEfficiency(m_powerLevel);
    m_transferRate = calculateTransferRate(m_powerLevel);
}

PlasmaFlashFeature::~PlasmaFlashFeature()
{
}

bool PlasmaFlashFeature::ignitePlasma(int powerLevel)
{
    if (m_plasmaActive) {
        emit plasmaError("Plasma already ignited");
        return false;
    }

    if (!checkSafetySystems()) {
        emit plasmaError("Safety systems not ready");
        return false;
    }

    if (powerLevel < 1 || powerLevel > 100) {
        emit plasmaError("Invalid power level");
        return false;
    }

    m_powerLevel = powerLevel;
    m_plasmaActive = true;
    m_ignitionCount++;
    m_energyEfficiency = calculateEnergyEfficiency(m_powerLevel);
    m_transferRate = calculateTransferRate(m_powerLevel);

    emit plasmaIgnited(m_powerLevel);
    emit plasmaStabilized();

    return true;
}

bool PlasmaFlashFeature::stabilizePlasmaChannel()
{
    if (!m_plasmaActive) {
        emit plasmaError("Plasma not ignited");
        return false;
    }

    // Stabilization logic
    emit plasmaStabilized();
    return true;
}

bool PlasmaFlashFeature::plasmaFlash(const QString &firmwarePath, int powerLevel)
{
    if (!ignitePlasma(powerLevel)) {
        return false;
    }

    if (firmwarePath.isEmpty()) {
        emit plasmaError("Firmware path cannot be empty");
        return false;
    }

    // Simulate plasma flashing
    emit plasmaFlashProgress(0);

    for (int i = 0; i <= 100; i += 20) {
        emit plasmaFlashProgress(i);
    }

    emit plasmaFlashProgress(100);
    emit plasmaFlashComplete(true);

    return true;
}

void PlasmaFlashFeature::extinguishPlasma()
{
    if (!m_plasmaActive) {
        return;
    }

    m_plasmaActive = false;
    m_powerLevel = 0;
    m_energyEfficiency = 0.0;
    m_transferRate = 0.0;

    emit plasmaExtinguished();
}

void PlasmaFlashFeature::setPowerLevel(int level)
{
    m_powerLevel = qBound(1, level, 100);
    if (m_plasmaActive) {
        m_energyEfficiency = calculateEnergyEfficiency(m_powerLevel);
        m_transferRate = calculateTransferRate(m_powerLevel);
    }
    emit plasmaIgnited(m_powerLevel);
}

int PlasmaFlashFeature::getPowerLevel() const
{
    return m_powerLevel;
}

double PlasmaFlashFeature::getEnergyEfficiency() const
{
    return m_energyEfficiency;
}

double PlasmaFlashFeature::getTransferRate() const
{
    return m_transferRate;
}

bool PlasmaFlashFeature::isPlasmaActive() const
{
    return m_plasmaActive;
}

bool PlasmaFlashFeature::checkSafetySystems()
{
    m_safetySystemsOk = performSafetyCheck();
    m_safetyStatus = m_safetySystemsOk ? "OK" : "FAILED";
    return m_safetySystemsOk;
}

void PlasmaFlashFeature::emergencyShutdown()
{
    extinguishPlasma();
    m_safetySystemsOk = false;
    m_safetyStatus = "EMERGENCY SHUTDOWN";
    emit plasmaWarning("Emergency shutdown activated");
}

QString PlasmaFlashFeature::getSafetyStatus() const
{
    return m_safetyStatus;
}

void PlasmaFlashFeature::onPowerLevelChange(int level)
{
    setPowerLevel(level);
}

void PlasmaFlashFeature::onPlasmaStatusCheck()
{
    checkSafetySystems();
}

void PlasmaFlashFeature::onEmergencyStop()
{
    emergencyShutdown();
}

double PlasmaFlashFeature::calculateTransferRate(int powerLevel)
{
    // Transfer rate increases with power but with diminishing returns
    return 10.0 + (powerLevel * 0.5) + (powerLevel * powerLevel * 0.001);
}

double PlasmaFlashFeature::calculateEnergyEfficiency(int powerLevel)
{
    // Efficiency peaks around 70-80% power
    double optimal = 75.0;
    double diff = qAbs(powerLevel - optimal);
    return 1.0 - (diff * diff * 0.0005);
}

bool PlasmaFlashFeature::performSafetyCheck()
{
    // Always pass for simulation
    return true;
}
