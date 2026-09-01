#ifndef GRAVITYFLASHFEATURE_H
#define GRAVITYFLASHFEATURE_H

#include <QObject>
#include <QString>

class GravityFlashFeature : public QObject
{
    Q_OBJECT

public:
    explicit GravityFlashFeature(QObject *parent = nullptr);
    ~GravityFlashFeature();

    // Gravity operations
    bool generateGravityWave(int strength);
    bool createGravityField(const QString &deviceId, int strength);
    bool gravityFlash(const QString &firmwarePath, int strength);
    void dissolveGravityField();

    // Gravity properties
    void setStrength(int strength);
    int getStrength() const;
    double getFieldRadius() const;
    double getTransferEfficiency() const;
    bool isFieldActive() const;

    // Safety
    bool checkGravitySafety(int strength);
    void emergencyFieldDissolve();
    QString getSafetyStatus() const;

signals:
    void gravityWaveGenerated(int strength);
    void gravityFieldCreated(double radius);
    void gravityFlashProgress(int percentage);
    void gravityFlashComplete(bool success);
    void gravityFieldDissolved();
    void gravityWarning(const QString &warning);
    void gravityError(const QString &error);

public slots:
    void onStrengthChange(int strength);
    void onFieldStatusCheck();
    void onEmergencyDissolve();

private:
    int m_strength;
    double m_fieldRadius;
    double m_transferEfficiency;
    bool m_fieldActive;
    bool m_safetyOk;
    QString m_safetyStatus;
    int m_operationCount;

    // Helper methods
    double calculateFieldRadius(int strength);
    double calculateTransferEfficiency(int strength);
    bool performSafetyCheck(int strength);
    QString getGravityUnit(int strength);
};

#endif // GRAVITYFLASHFEATURE_H
