#include "SingularityFlashFeature.h"
#include <QDebug>
#include <cmath>

SingularityFlashFeature::SingularityFlashFeature(QObject *parent) :
    QObject(parent),
    m_singularityMass(0.0),
    m_eventHorizonRadius(0.0),
    m_stabilityFactor(0.0),
    m_singularityActive(false),
    m_containmentOk(true),
    m_creationCount(0),
    m_flashCount(0),
    m_totalStability(0.0)
{
    m_containmentStatus = "STABLE";
}

SingularityFlashFeature::~SingularityFlashFeature()
{
}

bool SingularityFlashFeature::createSingularity()
{
    if (m_singularityActive) {
        emit containmentAlert("Singularity already exists!");
        return false;
    }

    if (!checkContainmentField()) {
        emit containmentAlert("Containment field not ready!");
        return false;
    }

    m_singularityMass = 1.0; // Planck mass units
    m_eventHorizonRadius = calculateEventHorizon();
    m_stabilityFactor = calculateStabilityFactor();
    m_singularityActive = true;
    m_creationCount++;

    emit singularityCreated();
    emit singularityStabilized(m_stabilityFactor);

    return true;
}

bool SingularityFlashFeature::stabilizeSingularity()
{
    if (!m_singularityActive) {
        emit containmentAlert("No singularity to stabilize!");
        return false;
    }

    m_stabilityFactor = calculateStabilityFactor();
    m_totalStability += m_stabilityFactor;

    emit singularityStabilized(m_stabilityFactor);
    return true;
}

bool SingularityFlashFeature::singularityFlash(const QString &firmwarePath)
{
    if (!m_singularityActive) {
        emit containmentAlert("No singularity active!");
        return false;
    }

    if (firmwarePath.isEmpty()) {
        emit containmentAlert("Firmware path cannot be empty!");
        return false;
    }

    m_flashCount++;

    // Simulate singularity flashing
    emit singularityFlashProgress(0);

    for (int i = 0; i <= 100; i += 10) {
        emit singularityFlashProgress(i);
    }

    emit singularityFlashProgress(100);
    emit singularityFlashComplete(true);

    return true;
}

bool SingularityFlashFeature::destroySingularity()
{
    if (!m_singularityActive) {
        emit containmentAlert("No singularity to destroy!");
        return false;
    }

    performEmergencyShutdown();
    m_singularityActive = false;
    m_singularityMass = 0.0;
    m_eventHorizonRadius = 0.0;
    m_stabilityFactor = 0.0;

    emit singularityDestroyed();
    return true;
}

double SingularityFlashFeature::getSingularityMass() const
{
    return m_singularityMass;
}

double SingularityFlashFeature::getEventHorizonRadius() const
{
    return m_eventHorizonRadius;
}

double SingularityFlashFeature::getStabilityFactor() const
{
    return m_stabilityFactor;
}

bool SingularityFlashFeature::isSingularityActive() const
{
    return m_singularityActive;
}

bool SingularityFlashFeature::checkContainmentField()
{
    m_containmentOk = verifyContainmentIntegrity();
    m_containmentStatus = m_containmentOk ? "STABLE" : "COMPROMISED";
    return m_containmentOk;
}

void SingularityFlashFeature::activateEmergencyProtocol()
{
    if (m_singularityActive) {
        performEmergencyShutdown();
    }
    m_containmentOk = false;
    m_containmentStatus = "EMERGENCY ACTIVE";
    emit containmentWarning("Emergency containment protocol activated!");
}

QString SingularityFlashFeature::getContainmentStatus() const
{
    return m_containmentStatus;
}

int SingularityFlashFeature::getCreationCount() const
{
    return m_creationCount;
}

int SingularityFlashFeature::getFlashCount() const
{
    return m_flashCount;
}

double SingularityFlashFeature::getAverageStability() const
{
    return m_creationCount > 0 ? m_totalStability / m_creationCount : 0.0;
}

void SingularityFlashFeature::onCreateRequest()
{
    createSingularity();
}

void SingularityFlashFeature::onStabilizeRequest()
{
    stabilizeSingularity();
}

void SingularityFlashFeature::onFlashRequest(const QString &firmware)
{
    singularityFlash(firmware);
}

void SingularityFlashFeature::onDestroyRequest()
{
    destroySingularity();
}

double SingularityFlashFeature::calculateEventHorizon()
{
    // Schwarzschild radius: R = 2GM/c^2
    // Simplified for simulation
    return m_singularityMass * 2.0;
}

double SingularityFlashFeature::calculateStabilityFactor()
{
    // Stability decreases with mass but increases with containment
    double massFactor = 1.0 - qMin(m_singularityMass * 0.1, 0.5);
    double containmentFactor = m_containmentOk ? 1.0 : 0.3;
    return (massFactor + containmentFactor) * 0.5;
}

bool SingularityFlashFeature::verifyContainmentIntegrity()
{
    // Always pass for simulation
    return true;
}

void SingularityFlashFeature::performEmergencyShutdown()
{
    // In real implementation, this would trigger safety protocols
    emit containmentWarning("Emergency shutdown sequence initiated");
}
