#ifndef MODERNMAINWINDOW_H
#define MODERNMAINWINDOW_H

#include <QMainWindow>
#include <QScopedPointer>
#include <QTabWidget>
#include <QStackedWidget>
#include <QDockWidget>
#include <QStatusBar>
#include <QToolBar>
#include <QSystemTrayIcon>
#include <memory>

class DashboardWidget;
class DeviceManager;
class FlasherWidget;
class AdvancedOptions;
class LogViewer;
class SettingsDialog;
class AboutDialog;
class ProgressIndicator;
class DeviceInfoPanel;
class ScatterFileEditor;
class MemoryBrowser;
class BackupRestore;
class MultiFlashManager;
class ConnectionWizard;
class StatisticsWidget;
class QuickActions;
class StatusBar;

namespace Ui {
class ModernMainWindow;
}

class ModernMainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ModernMainWindow(QWidget *parent = nullptr);
    ~ModernMainWindow() override;

    // UI Setup
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    void setupDockWidgets();
    void setupCentralWidget();
    void setupConnections();
    void setupStyles();
    void loadSettings();
    void saveSettings();

    // Feature accessors
    DashboardWidget* dashboard() const;
    DeviceManager* deviceManager() const;
    FlasherWidget* flasher() const;
    AdvancedOptions* advancedOptions() const;
    LogViewer* logViewer() const;
    BackupRestore* backupRestore() const;
    MultiFlashManager* multiFlashManager() const;
    MemoryBrowser* memoryBrowser() const;
    ScatterFileEditor* scatterEditor() const;

signals:
    void deviceConnected(const QString& deviceInfo);
    void deviceDisconnected();
    void flashStarted();
    void flashCompleted(bool success);
    void settingsChanged();

public slots:
    void onDeviceConnected(const QString& deviceInfo);
    void onDeviceDisconnected();
    void onFlashStarted();
    void onFlashCompleted(bool success);
    void showDashboard();
    void showFlasher();
    void showAdvancedOptions();
    void showLogViewer();
    void showBackupRestore();
    void showMultiFlashManager();
    void showMemoryBrowser();
    void showScatterEditor();
    void showSettings();
    void showAbout();
    void showConnectionWizard();
    void checkForUpdates();
    void toggleDarkTheme(bool enabled);
    void exitApplication();

protected:
    void closeEvent(QCloseEvent *event) override;
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;

private:
    void createActions();
    void createTrayIcon();
    void setupTheme();
    void loadLanguage();
    void initializeComponents();

    // UI Components
    Ui::ModernMainWindow *ui;
    QScopedPointer<DashboardWidget> m_dashboard;
    QScopedPointer<DeviceManager> m_deviceManager;
    QScopedPointer<FlasherWidget> m_flasher;
    QScopedPointer<AdvancedOptions> m_advancedOptions;
    QScopedPointer<LogViewer> m_logViewer;
    QScopedPointer<SettingsDialog> m_settingsDialog;
    QScopedPointer<AboutDialog> m_aboutDialog;
    QScopedPointer<ProgressIndicator> m_progressIndicator;
    QScopedPointer<DeviceInfoPanel> m_deviceInfoPanel;
    QScopedPointer<ScatterFileEditor> m_scatterEditor;
    QScopedPointer<MemoryBrowser> m_memoryBrowser;
    QScopedPointer<BackupRestore> m_backupRestore;
    QScopedPointer<MultiFlashManager> m_multiFlashManager;
    QScopedPointer<ConnectionWizard> m_connectionWizard;
    QScopedPointer<StatisticsWidget> m_statisticsWidget;
    QScopedPointer<QuickActions> m_quickActions;
    QScopedPointer<StatusBar> m_statusBar;

    // Central Widget
    QTabWidget *m_tabWidget;
    QStackedWidget *m_stackedWidget;

    // Dock Widgets
    QDockWidget *m_deviceDock;
    QDockWidget *m_logDock;
    QDockWidget *m_statisticsDock;

    // Toolbars
    QToolBar *m_mainToolBar;
    QToolBar *m_quickAccessToolBar;

    // Actions
    QAction *m_connectAction;
    QAction *m_disconnectAction;
    QAction *m_flashAction;
    QAction *m_stopAction;
    QAction *m_settingsAction;
    QAction *m_exitAction;
    QAction *m_darkThemeAction;
    QAction *m_checkUpdateAction;
    QAction *m_aboutAction;

    // System tray
    QSystemTrayIcon *m_trayIcon;
    
    // State
    bool m_darkThemeEnabled;
    bool m_maximized;
    bool m_fullScreen;
};

#endif // MODERNMAINWINDOW_H
