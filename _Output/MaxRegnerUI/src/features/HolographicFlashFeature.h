#ifndef HOLOGRAPHICFLASHFEATURE_H
#define HOLOGRAPHICFLASHFEATURE_H

#include <QObject>
#include <QString>
#include <QSize>

class HolographicFlashFeature : public QObject
{
    Q_OBJECT

public:
    explicit HolographicFlashFeature(QObject *parent = nullptr);
    ~HolographicFlashFeature();

    // Holographic operations
    bool createHologram(const QString &firmwarePath, const QSize &resolution);
    bool projectHologram(const QString &deviceId);
    bool holographicFlash(const QString &deviceId, const QSize &resolution);
    void clearHologram();

    // Resolution settings
    enum Resolution {
        RES_4K = 0,
        RES_8K = 1,
        RES_16K = 2,
        RES_CUSTOM = 3
    };

    void setResolution(Resolution resolution);
    Resolution getResolution() const;
    QSize getResolutionSize() const;

    // Hologram properties
    int getHologramCount() const;
    double getProjectionStrength() const;
    bool isHologramActive() const;

    // Quality settings
    void setQualityLevel(int level);
    int getQualityLevel() const;

signals:
    void hologramCreated(const QSize &size);
    void hologramProjected(const QString &deviceId);
    void holographicFlashProgress(int percentage);
    void holographicFlashComplete(bool success);
    void hologramCleared();
    void projectionError(const QString &error);

public slots:
    void onCreateHologram(const QString &path, const QSize &size);
    void onProjectHologram(const QString &deviceId);
    void onQualityChange(int level);

private:
    Resolution m_resolution;
    QSize m_customResolution;
    int m_qualityLevel;
    int m_hologramCount;
    double m_projectionStrength;
    bool m_hologramActive;
    QString m_currentHologramPath;

    // Helper methods
    QSize resolutionToSize(Resolution res);
    double calculateProjectionStrength(int quality);
    bool validateHologramData(const QString &path);
};

#endif // HOLOGRAPHICFLASHFEATURE_H
