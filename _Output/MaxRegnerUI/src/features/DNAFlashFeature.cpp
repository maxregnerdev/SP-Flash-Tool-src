#include "DNAFlashFeature.h"
#include <QDebug>
#include <QUuid>

DNAFlashFeature::DNAFlashFeature(QObject *parent) :
    QObject(parent),
    m_universalMode(false),
    m_extractionCount(0),
    m_modificationCount(0)
{
}

DNAFlashFeature::~DNAFlashFeature()
{
}

bool DNAFlashFeature::extractDNA(const QString &deviceId)
{
    if (deviceId.isEmpty()) {
        emit dnaError("Device ID cannot be empty");
        return false;
    }

    QString signature = generateDNASignature(deviceId);
    m_dnaSequences[deviceId] = signature;
    m_originalSequences[deviceId] = signature;
    m_modifiedFlags[deviceId] = false;
    m_extractionCount++;

    emit dnaExtracted(deviceId, signature);
    return true;
}

bool DNAFlashFeature::modifyDNA(const QString &deviceId, const QString &modification)
{
    if (!m_dnaSequences.contains(deviceId)) {
        emit dnaError("Device DNA not extracted yet");
        return false;
    }

    if (!validateDNASequence(m_dnaSequences[deviceId])) {
        emit dnaError("Invalid DNA sequence");
        return false;
    }

    QString modified = m_dnaSequences[deviceId] + "[MODIFIED:" + modification + "]";
    m_dnaSequences[deviceId] = modified;
    m_modifiedFlags[deviceId] = true;
    m_modificationCount++;

    emit dnaModified(deviceId, modification);
    return true;
}

bool DNAFlashFeature::dnaFlash(const QString &firmwarePath, const QString &deviceId)
{
    if (firmwarePath.isEmpty()) {
        emit dnaError("Firmware path cannot be empty");
        return false;
    }

    if (!m_dnaSequences.contains(deviceId)) {
        if (!extractDNA(deviceId)) {
            return false;
        }
    }

    if (m_universalMode && !m_modifiedFlags.value(deviceId, false)) {
        // Apply universal modification
        modifyDNA(deviceId, createUniversalModification());
    }

    // Simulate DNA flashing
    emit dnaFlashProgress(0);

    for (int i = 0; i <= 100; i += 10) {
        emit dnaFlashProgress(i);
    }

    emit dnaFlashProgress(100);
    emit dnaFlashComplete(true);

    return true;
}

QString DNAFlashFeature::analyzeDNA(const QString &deviceId)
{
    if (!m_dnaSequences.contains(deviceId)) {
        return "DNA not extracted";
    }

    QString dna = m_dnaSequences[deviceId];
    bool modified = m_modifiedFlags.value(deviceId, false);

    return QString("DNA Analysis:\n"
                  "Device: %1\n"
                  "Sequence Length: %2\n"
                  "Modified: %3\n"
                  "Integrity: %4")
            .arg(deviceId)
            .arg(dna.length())
            .arg(modified ? "Yes" : "No")
            .arg(verifyDNAIntegrity(deviceId) ? "OK" : "COMPROMISED");
}

QString DNAFlashFeature::getDNASequence(const QString &deviceId) const
{
    return m_dnaSequences.value(deviceId, "");
}

void DNAFlashFeature::setDNASequence(const QString &deviceId, const QString &sequence)
{
    if (validateDNASequence(sequence)) {
        m_dnaSequences[deviceId] = sequence;
    }
}

bool DNAFlashFeature::isDNAModified(const QString &deviceId) const
{
    return m_modifiedFlags.value(deviceId, false);
}

bool DNAFlashFeature::checkUniversalCompatibility(const QString &deviceId)
{
    if (!m_dnaSequences.contains(deviceId)) {
        return false;
    }
    return m_modifiedFlags.value(deviceId, false) || m_universalMode;
}

QStringList DNAFlashFeature::getCompatibleFirmwares(const QString &deviceId) const
{
    QStringList firmwares;
    if (checkUniversalCompatibility(deviceId)) {
        firmwares << "All MT65xx" << "All MT67xx" << "All MT81xx" << "Universal";
    } else {
        firmwares << "MT6572" << "MT6580";
    }
    return firmwares;
}

void DNAFlashFeature::enableUniversalMode(bool enable)
{
    m_universalMode = enable;
}

bool DNAFlashFeature::isUniversalMode() const
{
    return m_universalMode;
}

void DNAFlashFeature::onExtractRequest(const QString &deviceId)
{
    extractDNA(deviceId);
}

void DNAFlashFeature::onModifyRequest(const QString &deviceId, const QString &modification)
{
    modifyDNA(deviceId, modification);
}

void DNAFlashFeature::onDNAFlashRequest(const QString &firmware, const QString &deviceId)
{
    dnaFlash(firmware, deviceId);
}

QString DNAFlashFeature::generateDNASignature(const QString &deviceId)
{
    // Generate a unique DNA-like signature
    QString base = deviceId + QUuid::createUuid().toString().left(8);
    QString signature;
    
    for (int i = 0; i < 100; ++i) {
        int r = (base.hash() + i) % 4;
        switch (r) {
        case 0: signature += 'A'; break;
        case 1: signature += 'T'; break;
        case 2: signature += 'C'; break;
        case 3: signature += 'G'; break;
        }
    }
    
    return signature;
}

bool DNAFlashFeature::validateDNASequence(const QString &sequence)
{
    // Check if sequence contains only valid DNA characters
    for (QChar c : sequence) {
        if (!"ATCGatcg".contains(c)) {
            return false;
        }
    }
    return !sequence.isEmpty();
}

QString DNAFlashFeature::createUniversalModification()
{
    return "UNIVERSAL_COMPATIBILITY_GENE";
}

bool DNAFlashFeature::verifyDNAIntegrity(const QString &deviceId)
{
    if (!m_dnaSequences.contains(deviceId)) {
        return false;
    }
    
    QString current = m_dnaSequences[deviceId];
    QString original = m_originalSequences.value(deviceId, "");
    
    // If modified, integrity is lower
    if (m_modifiedFlags.value(deviceId, false)) {
        return current.length() > original.length();
    }
    
    return current == original;
}
