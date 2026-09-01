#ifndef PLASMAFLASHFEATURE_H
#define PLASMAFLASHFEATURE_H

#include <QObject>
#include <QString>

class PlasmaFlashFeature : public QObject
{
    Q_OBJECT

public:
    explicit PlasmaFlashFeature(QObject *parent = nullptr);
    ~PlasmaFlashFeature();

    // Plasma operations
    bool ignitePlasma(int powerLevel);
    bool stabilizePlasmaChannel();
    bool plasmaFlash(const QString &firmwarePath, int powerLevel);
    void extinguishPlasma();

    // Plasma properties
    void setPowerLevel(int level);
    int getPowerLevel() const;
    double getEnergyEfficiency() const;
    double getTransferRate() const;
    bool isPlasmaActive() const;

    // Safety
    bool checkSafetySystems();
    void emergencyShutdown();
    QString getSafetyStatus() const;

signals:
    void plasmaIgnited(int powerLevel);
    void plasmaStabilized();
    void plasmaFlashProgress(int percentage);
    void plasmaFlashComplete(bool success);
    void plasmaExtinguished();
    void plasmaWarning(const QString &warning);
    void plasmaError(const QString &error);

public slots:
    void onPowerLevelChange(int level);
    void onPlasmaStatusCheck();
    void onEmergencyStop();

private:
    int m_powerLevel;
    double m_energyEfficiency;
    double m_transferRate;
    bool m_plasmaActive;
    bool m_safetySystemsOk;
    QString m_safetyStatus;
    int m_ignitionCount;

    // Helper methods
    double calculateTransferRate(int powerLevel);
    double calculateEnergyEfficiency(int powerLevel);
    bool performSafetyCheck();
};

#endif // PLASMAFLASHFEATURE_H
