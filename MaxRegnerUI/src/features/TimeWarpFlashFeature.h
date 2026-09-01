#ifndef TIMEWARPFLASHFEATURE_H
#define TIMEWARPFLASHFEATURE_H

#include <QObject>
#include <QString>
#include <QDateTime>

class TimeWarpFlashFeature : public QObject
{
    Q_OBJECT

public:
    explicit TimeWarpFlashFeature(QObject *parent = nullptr);
    ~TimeWarpFlashFeature();

    // Time manipulation operations
    bool freezeTime();
    bool createTimeWarp(const QDateTime &targetTime);
    bool timeWarpFlash(const QString &firmwarePath, const QDateTime &targetTime);
    bool reverseTime(double seconds);
    void restoreTime();

    // Temporal state
    bool isTimeFrozen() const;
    bool isInWarp() const;
    QDateTime getCurrentTemporalPosition() const;
    double getTemporalStability() const;

    // Time travel statistics
    int getTimeJumpCount() const;
    int getFlashCount() const;
    double getTemporalAccuracy() const;

signals:
    void timeFrozen();
    void timeWarpCreated(const QDateTime &targetTime);
    void timeWarpProgress(int percentage);
    void timeWarpComplete(bool success);
    void timeReversed(double seconds);
    void timeRestored();
    void temporalWarning(const QString &warning);
    void temporalError(const QString &error);

public slots:
    void onFreezeRequest();
    void onWarpRequest(const QDateTime &target);
    void onReverseRequest(double seconds);
    void onRestoreRequest();

private:
    bool m_timeFrozen;
    bool m_inWarp;
    QDateTime m_currentPosition;
    QDateTime m_originalPosition;
    double m_temporalStability;
    int m_timeJumpCount;
    int m_flashCount;
    double m_temporalAccuracy;

    // Helper methods
    bool checkTemporalIntegrity();
    double calculateTemporalStability();
    QDateTime calculateWarpTarget(const QDateTime &target);
};

#endif // TIMEWARPFLASHFEATURE_H
