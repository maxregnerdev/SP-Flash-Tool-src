#include "GravityFlashFeature.h"
#include <QDebug>
#include <cmath>

GravityFlashFeature::GravityFlashFeature(QObject *parent) :
    QObject(parent),
    m_strength(50),
    m_fieldRadius(0.0),
    m_transferEfficiency(0.0),
    m_fieldActive(false),
    m_safetyOk(true),
    m_operationCount(0)
{
    m_safetyStatus = "OK";
    m_fieldRadius = calculateFieldRadius(m_strength);
    m_transferEfficiency = calculateTransferEfficiency(m_strength);
}

GravityFlashFeature::~GravityFlashFeature()
{
}

bool GravityFlashFeature::generateGravityWave(int strength)
{
    if (!checkGravitySafety(strength)) {
        emit gravityError("Safety check failed");
        return false;
    }

    setStrength(strength);
    m_fieldActive = true;
    m_operationCount++;

    emit gravityWaveGenerated(m_strength);
    return true;
}

bool GravityFlashFeature::createGravityField(const QString &deviceId, int strength)
{
    if (!generateGravityWave(strength)) {
        return false;
    }

    m_fieldRadius = calculateFieldRadius(strength);
    emit gravityFieldCreated(m_fieldRadius);
    return true;
}

bool GravityFlashFeature::gravityFlash(const QString &firmwarePath, int strength)
{
    if (firmwarePath.isEmpty()) {
        emit gravityError("Firmware path cannot be empty");
        return false;
    }

    if (!createGravityField("TARGET", strength)) {
        return false;
    }

    // Simulate gravity flashing
    emit gravityFlashProgress(0);

    for (int i = 0; i <= 100; i += 15) {
        emit gravityFlashProgress(i);
    }

    emit gravityFlashProgress(100);
    emit gravityFlashComplete(true);

    return true;
}

void GravityFlashFeature::dissolveGravityField()
{
    m_fieldActive = false;
    m_strength = 0;
    m_fieldRadius = 0.0;
    m_transferEfficiency = 0.0;

    emit gravityFieldDissolved();
}

void GravityFlashFeature::setStrength(int strength)
{
    m_strength = qBound(1, strength, 100);
    if (m_fieldActive) {
        m_fieldRadius = calculateFieldRadius(m_strength);
        m_transferEfficiency = calculateTransferEfficiency(m_strength);
    }
}

int GravityFlashFeature::getStrength() const
{
    return m_strength;
}

double GravityFlashFeature::getFieldRadius() const
{
    return m_fieldRadius;
}

double GravityFlashFeature::getTransferEfficiency() const
{
    return m_transferEfficiency;
}

bool GravityFlashFeature::isFieldActive() const
{
    return m_fieldActive;
}

bool GravityFlashFeature::checkGravitySafety(int strength)
{
    m_safetyOk = performSafetyCheck(strength);
    m_safetyStatus = m_safetyOk ? "OK" : "FAILED";
    return m_safetyOk;
}

void GravityFlashFeature::emergencyFieldDissolve()
{
    dissolveGravityField();
    m_safetyOk = false;
    m_safetyStatus = "EMERGENCY DISSOLVE";
    emit gravityWarning("Emergency field dissolution activated");
}

QString GravityFlashFeature::getSafetyStatus() const
{
    return m_safetyStatus;
}

void GravityFlashFeature::onStrengthChange(int strength)
{
    setStrength(strength);
}

void GravityFlashFeature::onFieldStatusCheck()
{
    checkGravitySafety(m_strength);
}

void GravityFlashFeature::onEmergencyDissolve()
{
    emergencyFieldDissolve();
}

double GravityFlashFeature::calculateFieldRadius(int strength)
{
    // Radius in meters (simulated)
    return strength * 0.1;
}

double GravityFlashFeature::calculateTransferEfficiency(int strength)
{
    // Efficiency curve: best around 70-80 strength
    double optimal = 75.0;
    double diff = qAbs(strength - optimal);
    return 1.0 - (diff * diff * 0.0002);
}

bool GravityFlashFeature::performSafetyCheck(int strength)
{
    // Always pass for simulation
    return strength <= 100;
}

QString GravityFlashFeature::getGravityUnit(int strength)
{
    if (strength < 10) return "mG";
    if (strength < 50) return "G";
    if (strength < 80) return "kG";
    return "MG";
}
