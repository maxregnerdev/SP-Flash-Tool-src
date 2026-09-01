#ifndef DNAFLASHFEATURE_H
#define DNAFLASHFEATURE_H

#include <QObject>
#include <QString>
#include <QVector>

class DNAFlashFeature : public QObject
{
    Q_OBJECT

public:
    explicit DNAFlashFeature(QObject *parent = nullptr);
    ~DNAFlashFeature();

    // DNA operations
    bool extractDNA(const QString &deviceId);
    bool modifyDNA(const QString &deviceId, const QString &modification);
    bool dnaFlash(const QString &firmwarePath, const QString &deviceId);
    QString analyzeDNA(const QString &deviceId);

    // DNA properties
    QString getDNASequence(const QString &deviceId) const;
    void setDNASequence(const QString &deviceId, const QString &sequence);
    bool isDNAModified(const QString &deviceId) const;

    // Compatibility
    bool checkUniversalCompatibility(const QString &deviceId);
    QStringList getCompatibleFirmwares(const QString &deviceId) const;
    void enableUniversalMode(bool enable);
    bool isUniversalMode() const;

signals:
    void dnaExtracted(const QString &deviceId, const QString &sequence);
    void dnaModified(const QString &deviceId, const QString &modification);
    void dnaFlashProgress(int percentage);
    void dnaFlashComplete(bool success);
    void compatibilityChecked(bool compatible);
    void dnaError(const QString &error);

public slots:
    void onExtractRequest(const QString &deviceId);
    void onModifyRequest(const QString &deviceId, const QString &modification);
    void onDNAFlashRequest(const QString &firmware, const QString &deviceId);

private:
    QMap<QString, QString> m_dnaSequences;
    QMap<QString, QString> m_originalSequences;
    QMap<QString, bool> m_modifiedFlags;
    bool m_universalMode;
    int m_extractionCount;
    int m_modificationCount;
    QString m_lastError;

    // Helper methods
    QString generateDNASignature(const QString &deviceId);
    bool validateDNASequence(const QString &sequence);
    QString createUniversalModification();
    bool verifyDNAIntegrity(const QString &deviceId);
};

#endif // DNAFLASHFEATURE_H
