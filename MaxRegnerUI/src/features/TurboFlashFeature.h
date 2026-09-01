#ifndef TURBOFLASHFEATURE_H
#define TURBOFLASHFEATURE_H

#include <QObject>
#include <QString>
#include <QVector>

class QProgressBar;

class TurboFlashFeature : public QObject
{
    Q_OBJECT

public:
    explicit TurboFlashFeature(QObject *parent = nullptr);
    ~TurboFlashFeature();

    // Turbo flash operations
    bool startTurboFlash(const QString &firmwarePath, int deviceCount = 1);
    void stopTurboFlash();
    void setSpeedMultiplier(double multiplier);
    double getSpeedMultiplier() const;

    // Statistics
    int getFlashCount() const;
    int getSuccessCount() const;
    double getAverageSpeed() const;
    QString getLastError() const;

signals:
    void progressUpdated(int percentage);
    void flashCompleted(bool success, const QString &message);
    void speedChanged(double speed);
    void deviceConnected(int count);
    void errorOccurred(const QString &error);

public slots:
    void onDeviceConnected();
    void onFlashProgress(int value);
    void onFlashComplete(bool success);

private:
    double m_speedMultiplier;
    int m_flashCount;
    int m_successCount;
    double m_totalSpeed;
    QString m_lastError;
    bool m_isRunning;
    QVector<double> m_speedHistory;

    // Helper methods
    double calculateOptimalSpeed(int deviceCount);
    void logFlashOperation(bool success, double speed);
};

#endif // TURBOFLASHFEATURE_H
