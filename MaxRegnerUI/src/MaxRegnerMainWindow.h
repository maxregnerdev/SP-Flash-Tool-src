#ifndef MAXREGNERMAINWINDOW_H
#define MAXREGNERMAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QPushButton>
#include <QProgressBar>
#include <QLabel>
#include <QTextEdit>
#include <QLineEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QSlider>
#include <QTableWidget>
#include <QStatusBar>
#include <QMenuBar>
#include <QAction>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QMessageBox>
#include <QFileDialog>
#include <QTimer>
#include <QDateTime>
#include <QMap>

// Forward declarations for ultra features
class TurboFlashFeature;
class QuantumFlashFeature;
class NeuralFlashFeature;
class PlasmaFlashFeature;
class HolographicFlashFeature;
class TeleportFlashFeature;
class TimeWarpFlashFeature;
class GravityFlashFeature;
class DNAFlashFeature;
class SingularityFlashFeature;

namespace Ui {
    class MaxRegnerMainWindow;
}

class MaxRegnerMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MaxRegnerMainWindow(QWidget *parent = nullptr);
    ~MaxRegnerMainWindow();

    // Feature accessors
    TurboFlashFeature* turboFlash() const;
    QuantumFlashFeature* quantumFlash() const;
    NeuralFlashFeature* neuralFlash() const;
    PlasmaFlashFeature* plasmaFlash() const;
    HolographicFlashFeature* holographicFlash() const;
    TeleportFlashFeature* teleportFlash() const;
    TimeWarpFlashFeature* timeWarpFlash() const;
    GravityFlashFeature* gravityFlash() const;
    DNAFlashFeature* dnaFlash() const;
    SingularityFlashFeature* singularityFlash() const;

    // Statistics tracking
    void updateStatistics(const QString &featureName, bool success);
    void loadStatistics();
    void saveStatistics();

private slots:
    // File menu actions
    void onActionNew();
    void onActionOpen();
    void onActionSave();
    void onActionExit();

    // Ultra feature actions
    void onTurboFlash();
    void onQuantumFlash();
    void onNeuralFlash();
    void onPlasmaFlash();
    void onHolographicFlash();
    void onTeleportFlash();
    void onTimeWarpFlash();
    void onGravityFlash();
    void onDNAFlash();
    void onSingularityFlash();

    // Help menu actions
    void onAbout();
    void onAboutMaxRegner();

    // Button click handlers
    void onTurboFlashClicked();
    void onSmartFlashClicked();
    void onBatchFlashClicked();
    void onQuantumEntangleClicked();
    void onQuantumSuperpositionClicked();
    void onAIOptimizeClicked();
    void onNeuralPredictClicked();
    void onLoadModelClicked();
    void onPlasmaIgniteClicked();
    void onPlasmaFlashClicked();
    void onHologramCreateClicked();
    void onHologramProjectClicked();
    void onBrowseSourceClicked();
    void onScanDeviceClicked();
    void onTeleportFlashClicked();
    void onTimeFreezeClicked();
    void onTimeWarpClicked();
    void onTimeReverseClicked();
    void onGravityWaveClicked();
    void onGravityFlashClicked();
    void onDNAExtractClicked();
    void onDNAModifyClicked();
    void onDNAFlashClicked();
    void onSingularityCreateClicked();
    void onSingularityFlashClicked();
    void onSingularityDestroyClicked();
    void onResetStatsClicked();

    // Progress updates
    void updateUltraFlashProgress(int value);
    void updateQuantumProgress(int value);
    void updatePlasmaProgress(int value);
    void updateSingularityProgress(int value);

    // Timer for animations
    void onAnimationTimer();

private:
    Ui::MaxRegnerMainWindow *ui;

    // Ultra features
    TurboFlashFeature *m_turboFlash;
    QuantumFlashFeature *m_quantumFlash;
    NeuralFlashFeature *m_neuralFlash;
    PlasmaFlashFeature *m_plasmaFlash;
    HolographicFlashFeature *m_holographicFlash;
    TeleportFlashFeature *m_teleportFlash;
    TimeWarpFlashFeature *m_timeWarpFlash;
    GravityFlashFeature *m_gravityFlash;
    DNAFlashFeature *m_dnaFlash;
    SingularityFlashFeature *m_singularityFlash;

    // Statistics
    QMap<QString, int> m_usageCount;
    QMap<QString, int> m_successCount;
    QMap<QString, QDateTime> m_lastUsed;

    // Animation timer
    QTimer *m_animationTimer;
    int m_animationCounter;

    // Setup UI connections
    void setupConnections();
    void setupFeatureConnections();
    void initializeStatisticsTable();
    void updateStatusBar();

    // Helper methods
    QString getCurrentTimestamp();
    void showFeatureMessage(const QString &title, const QString &message);
};

#endif // MAXREGNERMAINWINDOW_H
