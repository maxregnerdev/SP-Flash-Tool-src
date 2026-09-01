#ifndef SINGULARITYFLASHFEATURE_H
#define SINGULARITYFLASHFEATURE_H

#include <QObject>
#include <QString>

class SingularityFlashFeature : public QObject
{
    Q_OBJECT

public:
    explicit SingularityFlashFeature(QObject *parent = nullptr);
    ~SingularityFlashFeature();

    // Singularity operations
    bool createSingularity();
    bool stabilizeSingularity();
    bool singularityFlash(const QString &firmwarePath);
    bool destroySingularity();

    // Singularity properties
    double getSingularityMass() const;
    double getEventHorizonRadius() const;
    double getStabilityFactor() const;
    bool isSingularityActive() const;

    // Safety
    bool checkContainmentField();
    void activateEmergencyProtocol();
    QString getContainmentStatus() const;

    // Statistics
    int getCreationCount() const;
    int getFlashCount() const;
    double getAverageStability() const;

signals:
    void singularityCreated();
    void singularityStabilized(double stability);
    void singularityFlashProgress(int percentage);
    void singularityFlashComplete(bool success);
    void singularityDestroyed();
    void containmentWarning(const QString &warning);
    void containmentAlert(const QString &alert);

public slots:
    void onCreateRequest();
    void onStabilizeRequest();
    void onFlashRequest(const QString &firmware);
    void onDestroyRequest();

private:
    double m_singularityMass;
    double m_eventHorizonRadius;
    double m_stabilityFactor;
    bool m_singularityActive;
    bool m_containmentOk;
    QString m_containmentStatus;
    int m_creationCount;
    int m_flashCount;
    double m_totalStability;

    // Helper methods
    double calculateEventHorizon();
    double calculateStabilityFactor();
    bool verifyContainmentIntegrity();
    void performEmergencyShutdown();
};

#endif // SINGULARITYFLASHFEATURE_H
