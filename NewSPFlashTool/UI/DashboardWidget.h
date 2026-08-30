#ifndef DASHBOARDWIDGET_H
#define DASHBOARDWIDGET_H

#include <QWidget>
#include <QScopedPointer>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QProgressBar>
#include <QListWidget>
#include <QStackedWidget>

class DeviceInfoPanel;
class QuickActions;
class StatisticsWidget;

class DashboardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DashboardWidget(QWidget *parent = nullptr);
    ~DashboardWidget() override;

    // UI Setup
    void setupUI();
    void setupConnections();
    void setupStyles();

    // Information display
    void updateDeviceInfo(const QString& deviceInfo);
    void updateConnectionStatus(bool connected);
    void updateFlashStatus(const QString& status);
    void updateProgress(int percent);
    void updateStatistics();

    // Quick actions
    void addQuickAction(const QString& name, const QIcon& icon, const QObject* receiver, const char* slot);

signals:
    void connectRequested();
    void disconnectRequested();
    void flashRequested();
    void settingsRequested();
    void deviceInfoRequested();
    void backupRequested();
    void restoreRequested();

public slots:
    void onConnectClicked();
    void onDisconnectClicked();
    void onFlashClicked();
    void onSettingsClicked();
    void onDeviceInfoClicked();
    void onBackupClicked();
    void onRestoreClicked();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    // UI Components
    QScopedPointer<DeviceInfoPanel> m_deviceInfoPanel;
    QScopedPointer<QuickActions> m_quickActions;
    QScopedPointer<StatisticsWidget> m_statisticsWidget;

    // Layouts
    QVBoxLayout *m_mainLayout;
    QHBoxLayout *m_topLayout;
    QHBoxLayout *m_bottomLayout;
    QVBoxLayout *m_leftLayout;
    QVBoxLayout *m_rightLayout;

    // Widgets
    QGroupBox *m_connectionGroup;
    QGroupBox *m_quickActionsGroup;
    QGroupBox *m_statisticsGroup;
    QGroupBox *m_statusGroup;

    QLabel *m_connectionStatusLabel;
    QLabel *m_connectionStatusIcon;
    QLabel *m_flashStatusLabel;
    QLabel *m_progressLabel;
    QProgressBar *m_progressBar;

    QPushButton *m_connectButton;
    QPushButton *m_disconnectButton;
    QPushButton *m_flashButton;
    QPushButton *m_settingsButton;

    // State
    bool m_connected;
    bool m_flashing;
    int m_progress;
};

#endif // DASHBOARDWIDGET_H
