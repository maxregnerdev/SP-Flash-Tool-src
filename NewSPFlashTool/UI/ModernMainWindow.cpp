#include "ModernMainWindow.h"
#include "DashboardWidget.h"
#include "DeviceManager.h"
#include "FlasherWidget.h"
#include "AdvancedOptions.h"
#include "LogViewer.h"
#include "SettingsDialog.h"
#include "AboutDialog.h"
#include "ProgressIndicator.h"
#include "DeviceInfoPanel.h"
#include "ScatterFileEditor.h"
#include "MemoryBrowser.h"
#include "BackupRestore.h"
#include "MultiFlashManager.h"
#include "ConnectionWizard.h"
#include "StatisticsWidget.h"
#include "QuickActions.h"
#include "StatusBar.h"
#include "../Core/FlashEngine.h"
#include "../Core/DeviceDetector.h"
#include "../Utils/Logger.h"
#include "../Utils/VersionInfo.h"
#include "../Settings/AppSettings.h"
#include "../Utils/NotificationManager.h"
#include "../Utils/UpdateChecker.h"
#include <QApplication>
#include <QDesktopWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>
#include <QStyleFactory>
#include <QStyle>
#include <QPalette>
#include <QFile>
#include <QTextStream>
#include <QDragEnterEvent>
#include <QMimeData>
#include <QWindowStateChangeEvent>

ModernMainWindow::ModernMainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::ModernMainWindow),
    m_dashboard(new DashboardWidget(this)),
    m_deviceManager(new DeviceManager(this)),
    m_flasher(new FlasherWidget(this)),
    m_advancedOptions(new AdvancedOptions(this)),
    m_logViewer(new LogViewer(this)),
    m_settingsDialog(new SettingsDialog(this)),
    m_aboutDialog(new AboutDialog(this)),
    m_progressIndicator(new ProgressIndicator(this)),
    m_deviceInfoPanel(new DeviceInfoPanel(this)),
    m_scatterEditor(new ScatterFileEditor(this)),
    m_memoryBrowser(new MemoryBrowser(this)),
    m_backupRestore(new BackupRestore(this)),
    m_multiFlashManager(new MultiFlashManager(this)),
    m_connectionWizard(new ConnectionWizard(this)),
    m_statisticsWidget(new StatisticsWidget(this)),
    m_quickActions(new QuickActions(this)),
    m_statusBar(new StatusBar(this)),
    m_tabWidget(new QTabWidget(this)),
    m_stackedWidget(new QStackedWidget(this)),
    m_deviceDock(new QDockWidget("Device Info", this)),
    m_logDock(new QDockWidget("Log Output", this)),
    m_statisticsDock(new QDockWidget("Statistics", this)),
    m_mainToolBar(new QToolBar("Main Toolbar", this)),
    m_quickAccessToolBar(new QToolBar("Quick Access", this)),
    m_trayIcon(new QSystemTrayIcon(this)),
    m_darkThemeEnabled(false)
{
    setWindowTitle("MaxRegner Flash Tool v" + VersionInfo::getVersion());
    setWindowIcon(QIcon(":/images/app_icon.png"));
    
    setupUI();
    setupMenuBar();
    setupToolBar();
    setupStatusBar();
    setupDockWidgets();
    setupCentralWidget();
    setupConnections();
    setupStyles();
    
    createActions();
    createTrayIcon();
    
    loadSettings();
    loadLanguage();
    setupTheme();
    
    LOG_INFO("ModernMainWindow initialized");
}

ModernMainWindow::~ModernMainWindow()
{
    saveSettings();
    delete ui;
}

void ModernMainWindow::setupUI()
{
    resize(1200, 800);
    setMinimumSize(1024, 768);
    
    // Center window
    QRect screen = QApplication::desktop()->screenGeometry();
    int x = (screen.width() - width()) / 2;
    int y = (screen.height() - height()) / 2;
    move(x, y);
    
    // Set dark theme by default
    m_darkThemeEnabled = true;
}

void ModernMainWindow::setupMenuBar()
{
    QMenuBar *menuBar = new QMenuBar(this);
    
    // File menu
    QMenu *fileMenu = menuBar->addMenu("&File");
    fileMenu->addAction(m_connectAction = new QAction("&Connect Device", this));
    fileMenu->addAction(m_disconnectAction = new QAction("&Disconnect", this));
    fileMenu->addSeparator();
    fileMenu->addAction(m_flashAction = new QAction("&Start Flashing", this));
    fileMenu->addAction(m_stopAction = new QAction("S&top", this));
    fileMenu->addSeparator();
    fileMenu->addAction(m_exitAction = new QAction("E&xit", this));
    
    // Tools menu
    QMenu *toolsMenu = menuBar->addMenu("&Tools");
    toolsMenu->addAction("Scatter File Editor", this, &ModernMainWindow::showScatterEditor);
    toolsMenu->addAction("Memory Browser", this, &ModernMainWindow::showMemoryBrowser);
    toolsMenu->addAction("Backup & Restore", this, &ModernMainWindow::showBackupRestore);
    toolsMenu->addAction("Multi-Flash Manager", this, &ModernMainWindow::showMultiFlashManager);
    toolsMenu->addAction("Connection Wizard", this, &ModernMainWindow::showConnectionWizard);
    toolsMenu->addSeparator();
    toolsMenu->addAction(m_settingsAction = new QAction("&Settings", this));
    
    // View menu
    QMenu *viewMenu = menuBar->addMenu("&View");
    viewMenu->addAction(m_deviceDock->toggleViewAction());
    viewMenu->addAction(m_logDock->toggleViewAction());
    viewMenu->addAction(m_statisticsDock->toggleViewAction());
    viewMenu->addSeparator();
    viewMenu->addAction(m_darkThemeAction = new QAction("Dark Theme", this));
    m_darkThemeAction->setCheckable(true);
    m_darkThemeAction->setChecked(m_darkThemeEnabled);
    
    // Help menu
    QMenu *helpMenu = menuBar->addMenu("&Help");
    helpMenu->addAction(m_checkUpdateAction = new QAction("Check for &Updates", this));
    helpMenu->addAction(m_aboutAction = new QAction("&About", this));
    
    setMenuBar(menuBar);
}

void ModernMainWindow::setupToolBar()
{
    // Main toolbar
    m_mainToolBar->setMovable(true);
    m_mainToolBar->setFloatable(true);
    m_mainToolBar->addAction(m_connectAction);
    m_mainToolBar->addAction(m_disconnectAction);
    m_mainToolBar->addSeparator();
    m_mainToolBar->addAction(m_flashAction);
    m_mainToolBar->addAction(m_stopAction);
    m_mainToolBar->addSeparator();
    m_mainToolBar->addWidget(m_quickActions.data());
    
    addToolBar(Qt::TopToolBarArea, m_mainToolBar);
    
    // Quick access toolbar
    m_quickAccessToolBar->setMovable(true);
    m_quickAccessToolBar->setFloatable(true);
    addToolBarBreak(Qt::TopToolBarArea);
    addToolBar(Qt::TopToolBarArea, m_quickAccessToolBar);
}

void ModernMainWindow::setupStatusBar()
{
    m_statusBar->setSizeGripEnabled(true);
    m_statusBar->addPermanentWidget(new QLabel("MaxRegner Flash Tool v" + VersionInfo::getVersion()));
    setStatusBar(m_statusBar.data());
}

void ModernMainWindow::setupDockWidgets()
{
    // Device dock
    m_deviceDock->setObjectName("DeviceDock");
    m_deviceDock->setWidget(m_deviceInfoPanel.data());
    m_deviceDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::LeftDockWidgetArea, m_deviceDock);
    
    // Log dock
    m_logDock->setObjectName("LogDock");
    m_logDock->setWidget(m_logViewer.data());
    m_logDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::BottomDockWidgetArea, m_logDock);
    
    // Statistics dock
    m_statisticsDock->setObjectName("StatisticsDock");
    m_statisticsDock->setWidget(m_statisticsWidget.data());
    m_statisticsDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::RightDockWidgetArea, m_statisticsDock);
    
    // Tabify docks
    tabifyDockWidget(m_logDock, m_statisticsDock);
}

void ModernMainWindow::setupCentralWidget()
{
    // Setup tab widget
    m_tabWidget->setTabPosition(QTabWidget::North);
    m_tabWidget->setTabShape(QTabWidget::Rounded);
    m_tabWidget->setDocumentMode(true);
    m_tabWidget->setTabsClosable(false);
    
    // Add tabs
    m_tabWidget->addTab(m_dashboard.data(), QIcon(":/images/dashboard.png"), "Dashboard");
    m_tabWidget->addTab(m_flasher.data(), QIcon(":/images/flash.png"), "Flasher");
    m_tabWidget->addTab(m_advancedOptions.data(), QIcon(":/images/settings.png"), "Advanced");
    m_tabWidget->addTab(m_backupRestore.data(), QIcon(":/images/backup.png"), "Backup");
    m_tabWidget->addTab(m_memoryBrowser.data(), QIcon(":/images/memory.png"), "Memory");
    m_tabWidget->addTab(m_scatterEditor.data(), QIcon(":/images/scatter.png"), "Scatter");
    m_tabWidget->addTab(m_multiFlashManager.data(), QIcon(":/images/multi.png"), "Multi-Flash");
    
    setCentralWidget(m_tabWidget);
}

void ModernMainWindow::setupConnections()
{
    // Connect actions
    connect(m_connectAction, &QAction::triggered, m_deviceManager.data(), &DeviceManager::connectDevice);
    connect(m_disconnectAction, &QAction::triggered, m_deviceManager.data(), &DeviceManager::disconnectDevice);
    connect(m_flashAction, &QAction::triggered, m_flasher.data(), &FlasherWidget::startFlashing);
    connect(m_stopAction, &QAction::triggered, m_flasher.data(), &FlasherWidget::stopFlashing);
    connect(m_settingsAction, &QAction::triggered, this, &ModernMainWindow::showSettings);
    connect(m_exitAction, &QAction::triggered, this, &ModernMainWindow::exitApplication);
    connect(m_aboutAction, &QAction::triggered, this, &ModernMainWindow::showAbout);
    connect(m_checkUpdateAction, &QAction::triggered, this, &ModernMainWindow::checkForUpdates);
    connect(m_darkThemeAction, &QAction::toggled, this, &ModernMainWindow::toggleDarkTheme);
    
    // Connect device signals
    connect(m_deviceManager.data(), &DeviceManager::deviceConnected, this, &ModernMainWindow::onDeviceConnected);
    connect(m_deviceManager.data(), &DeviceManager::deviceDisconnected, this, &ModernMainWindow::onDeviceDisconnected);
    
    // Connect flash signals
    connect(m_flasher.data(), &FlasherWidget::flashStarted, this, &ModernMainWindow::onFlashStarted);
    connect(m_flasher.data(), &FlasherWidget::flashCompleted, this, &ModernMainWindow::onFlashCompleted);
    
    // Connect tray icon
    connect(m_trayIcon, &QSystemTrayIcon::activated, [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::DoubleClick) {
            show();
            raise();
            activateWindow();
        }
    });
}

void ModernMainWindow::setupStyles()
{
    QString styleSheet = 
        "QMainWindow { "
        "    background-color: #2b2b2b; "
        "    color: #ffffff; "
        "} "
        "QTabWidget::pane { "
        "    border: 1px solid #444; "
        "    background: #2b2b2b; "
        "} "
        "QTabBar::tab { "
        "    background: #444; "
        "    color: #fff; "
        "    padding: 8px 16px; "
        "    border: 1px solid #444; "
        "    border-bottom: none; "
        "} "
        "QTabBar::tab:selected { "
        "    background: #666; "
        "    border-bottom: 2px solid #00aaff; "
        "} "
        "QTabBar::tab:hover { "
        "    background: #555; "
        "} "
        "QDockWidget { "
        "    background: #2b2b2b; "
        "    color: #fff; "
        "    border: 1px solid #444; "
        "} "
        "QDockWidget::title { "
        "    background: #444; "
        "    color: #fff; "
        "    padding: 4px 8px; "
        "    border: none; "
        "} "
        "QMenuBar { "
        "    background: #333; "
        "    color: #fff; "
        "    padding: 4px; "
        "} "
        "QMenuBar::item { "
        "    padding: 4px 8px; "
        "    background: transparent; "
        "} "
        "QMenuBar::item:selected { "
        "    background: #555; "
        "} "
        "QMenu { "
        "    background: #444; "
        "    color: #fff; "
        "    border: 1px solid #666; "
        "} "
        "QMenu::item { "
        "    padding: 4px 24px 4px 8px; "
        "} "
        "QMenu::item:selected { "
        "    background: #666; "
        "} "
        "QToolBar { "
        "    background: #333; "
        "    color: #fff; "
        "    padding: 4px; "
        "    border: 1px solid #444; "
        "} "
        "QStatusBar { "
        "    background: #333; "
        "    color: #fff; "
        "    padding: 4px; "
        "} "
        "QPushButton { "
        "    background: #444; "
        "    color: #fff; "
        "    border: 1px solid #666; "
        "    padding: 6px 12px; "
        "    border-radius: 4px; "
        "} "
        "QPushButton:hover { "
        "    background: #555; "
        "} "
        "QPushButton:pressed { "
        "    background: #333; "
        "} "
        "QPushButton:disabled { "
        "    background: #2b2b2b; "
        "    color: #666; "
        "} "
        "QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox { "
        "    background: #333; "
        "    color: #fff; "
        "    border: 1px solid #666; "
        "    padding: 4px 8px; "
        "    border-radius: 4px; "
        "} "
        "QTextEdit, QPlainTextEdit { "
        "    background: #1e1e1e; "
        "    color: #fff; "
        "    border: 1px solid #444; "
        "    padding: 4px; "
        "} "
        "QGroupBox { "
        "    background: #2b2b2b; "
        "    color: #fff; "
        "    border: 1px solid #444; "
        "    padding: 8px; "
        "    margin-top: 8px; "
        "} "
        "QGroupBox::title { "
        "    color: #00aaff; "
        "    padding: 4px 8px; "
        "    background: #444; "
        "} "
        "QLabel { "
        "    color: #fff; "
        "} "
        "QCheckBox, QRadioButton { "
        "    color: #fff; "
        "    spacing: 4px; "
        "} "
        "QCheckBox::indicator, QRadioButton::indicator { "
        "    width: 16px; "
        "    height: 16px; "
        "} "
        "QCheckBox::indicator:checked { "
        "    image: url(:/images/checkbox_checked.png); "
        "} "
        "QCheckBox::indicator:unchecked { "
        "    image: url(:/images/checkbox_unchecked.png); "
        "} "
        "QProgressBar { "
        "    background: #333; "
        "    color: #fff; "
        "    border: 1px solid #666; "
        "    text-align: center; "
        "    border-radius: 4px; "
        "} "
        "QProgressBar::chunk { "
        "    background: #00aaff; "
        "    border-radius: 3px; "
        "} "
        "QTableView, QTreeView, QListView { "
        "    background: #2b2b2b; "
        "    color: #fff; "
        "    border: 1px solid #444; "
        "    gridline-color: #444; "
        "} "
        "QTableView::item, QTreeView::item, QListView::item { "
        "    padding: 4px; "
        "} "
        "QTableView::item:selected, QTreeView::item:selected, QListView::item:selected { "
        "    background: #00aaff; "
        "    color: #000; "
        "} "
        "QHeaderView::section { "
        "    background: #444; "
        "    color: #fff; "
        "    padding: 4px; "
        "    border: 1px solid #666; "
        "} "
        "QScrollBar:vertical, QScrollBar:horizontal { "
        "    background: #333; "
        "    border: 1px solid #444; "
        "    border-radius: 4px; "
        "} "
        "QScrollBar::handle:vertical, QScrollBar::handle:horizontal { "
        "    background: #666; "
        "    border-radius: 4px; "
        "} "
        "QScrollBar::handle:vertical:hover, QScrollBar::handle:horizontal:hover { "
        "    background: #888; "
        "} "
        "QScrollBar::add-line, QScrollBar::sub-line { "
        "    background: #444; "
        "    border: 1px solid #666; "
        "} "
        "QScrollBar::add-line:hover, QScrollBar::sub-line:hover { "
        "    background: #555; "
        "} "
        "QToolTip { "
        "    background: #1e1e1e; "
        "    color: #fff; "
        "    border: 1px solid #444; "
        "    padding: 4px 8px; "
        "    border-radius: 4px; "
        "}";
    
    setStyleSheet(styleSheet);
}

void ModernMainWindow::createActions()
{
    m_connectAction->setIcon(QIcon(":/images/connect.png"));
    m_connectAction->setShortcut(QKeySequence("Ctrl+N"));
    m_connectAction->setStatusTip("Connect to a Mediatek device");
    
    m_disconnectAction->setIcon(QIcon(":/images/disconnect.png"));
    m_disconnectAction->setShortcut(QKeySequence("Ctrl+D"));
    m_disconnectAction->setStatusTip("Disconnect from device");
    m_disconnectAction->setEnabled(false);
    
    m_flashAction->setIcon(QIcon(":/images/flash.png"));
    m_flashAction->setShortcut(QKeySequence("Ctrl+F"));
    m_flashAction->setStatusTip("Start flashing process");
    m_flashAction->setEnabled(false);
    
    m_stopAction->setIcon(QIcon(":/images/stop.png"));
    m_stopAction->setShortcut(QKeySequence("Ctrl+S"));
    m_stopAction->setStatusTip("Stop current operation");
    m_stopAction->setEnabled(false);
    
    m_settingsAction->setIcon(QIcon(":/images/settings.png"));
    m_settingsAction->setShortcut(QKeySequence("Ctrl+, "));
    m_settingsAction->setStatusTip("Open settings");
    
    m_exitAction->setIcon(QIcon(":/images/exit.png"));
    m_exitAction->setShortcut(QKeySequence("Ctrl+Q"));
    m_exitAction->setStatusTip("Exit application");
    
    m_checkUpdateAction->setIcon(QIcon(":/images/update.png"));
    m_checkUpdateAction->setStatusTip("Check for updates");
    
    m_aboutAction->setIcon(QIcon(":/images/about.png"));
    m_aboutAction->setShortcut(QKeySequence("F1"));
    m_aboutAction->setStatusTip("About MaxRegner Flash Tool");
}

void ModernMainWindow::createTrayIcon()
{
    m_trayIcon->setIcon(QIcon(":/images/app_icon.png"));
    m_trayIcon->setToolTip("MaxRegner Flash Tool v" + VersionInfo::getVersion());
    
    QMenu *trayMenu = new QMenu(this);
    trayMenu->addAction(m_connectAction);
    trayMenu->addAction(m_disconnectAction);
    trayMenu->addSeparator();
    trayMenu->addAction(m_flashAction);
    trayMenu->addAction(m_stopAction);
    trayMenu->addSeparator();
    trayMenu->addAction(m_settingsAction);
    trayMenu->addAction(m_checkUpdateAction);
    trayMenu->addSeparator();
    trayMenu->addAction("Show", this, [this]() {
        show();
        raise();
        activateWindow();
    });
    trayMenu->addAction(m_exitAction);
    
    m_trayIcon->setContextMenu(trayMenu);
    m_trayIcon->show();
}

void ModernMainWindow::setupTheme()
{
    if (m_darkThemeEnabled) {
        qApp->setStyle(QStyleFactory::create("Fusion"));
        setupStyles();
    } else {
        qApp->setStyle(QStyleFactory::create("Fusion"));
        // Light theme styles would go here
    }
}

void ModernMainWindow::loadLanguage()
{
    QString locale = AppSettings::getSetting("General", "Language", "en").toString();
    // Language loading would go here
}

void ModernMainWindow::loadSettings()
{
    QSettings settings("MaxRegnerDev", "FlashTool");
    
    restoreGeometry(settings.value("MainWindow/Geometry").toByteArray());
    restoreState(settings.value("MainWindow/State").toByteArray());
    
    m_darkThemeEnabled = settings.value("Appearance/DarkTheme", true).toBool();
    m_darkThemeAction->setChecked(m_darkThemeEnabled);
    
    m_deviceDock->setVisible(settings.value("Docks/DeviceVisible", true).toBool());
    m_logDock->setVisible(settings.value("Docks/LogVisible", true).toBool());
    m_statisticsDock->setVisible(settings.value("Docks/StatisticsVisible", false).toBool());
    
    LOG_INFO("Settings loaded");
}

void ModernMainWindow::saveSettings()
{
    QSettings settings("MaxRegnerDev", "FlashTool");
    
    settings.setValue("MainWindow/Geometry", saveGeometry());
    settings.setValue("MainWindow/State", saveState());
    settings.setValue("Appearance/DarkTheme", m_darkThemeEnabled);
    settings.setValue("Docks/DeviceVisible", m_deviceDock->isVisible());
    settings.setValue("Docks/LogVisible", m_logDock->isVisible());
    settings.setValue("Docks/StatisticsVisible", m_statisticsDock->isVisible());
    
    LOG_INFO("Settings saved");
}

void ModernMainWindow::initializeComponents()
{
    // Initialize all components
    m_deviceManager->initialize();
    m_flasher->initialize();
    m_logViewer->initialize();
    m_statisticsWidget->initialize();
    
    LOG_INFO("Components initialized");
}

// Feature accessors
DashboardWidget* ModernMainWindow::dashboard() const { return m_dashboard.data(); }
DeviceManager* ModernMainWindow::deviceManager() const { return m_deviceManager.data(); }
FlasherWidget* ModernMainWindow::flasher() const { return m_flasher.data(); }
AdvancedOptions* ModernMainWindow::advancedOptions() const { return m_advancedOptions.data(); }
LogViewer* ModernMainWindow::logViewer() const { return m_logViewer.data(); }
BackupRestore* ModernMainWindow::backupRestore() const { return m_backupRestore.data(); }
MultiFlashManager* ModernMainWindow::multiFlashManager() const { return m_multiFlashManager.data(); }
MemoryBrowser* ModernMainWindow::memoryBrowser() const { return m_memoryBrowser.data(); }
ScatterFileEditor* ModernMainWindow::scatterEditor() const { return m_scatterEditor.data(); }

// Slots
void ModernMainWindow::onDeviceConnected(const QString& deviceInfo)
{
    m_connectAction->setEnabled(false);
    m_disconnectAction->setEnabled(true);
    m_flashAction->setEnabled(true);
    m_stopAction->setEnabled(true);
    
    m_statusBar->showMessage("Device connected: " + deviceInfo, 5000);
    LOG_INFO("Device connected: " + deviceInfo);
    
    emit deviceConnected(deviceInfo);
}

void ModernMainWindow::onDeviceDisconnected()
{
    m_connectAction->setEnabled(true);
    m_disconnectAction->setEnabled(false);
    m_flashAction->setEnabled(false);
    m_stopAction->setEnabled(false);
    
    m_statusBar->showMessage("Device disconnected", 5000);
    LOG_INFO("Device disconnected");
    
    emit deviceDisconnected();
}

void ModernMainWindow::onFlashStarted()
{
    m_flashAction->setEnabled(false);
    m_connectAction->setEnabled(false);
    m_stopAction->setEnabled(true);
    
    m_statusBar->showMessage("Flashing started...", 5000);
    LOG_INFO("Flashing started");
    
    emit flashStarted();
}

void ModernMainWindow::onFlashCompleted(bool success)
{
    m_flashAction->setEnabled(true);
    m_connectAction->setEnabled(true);
    m_stopAction->setEnabled(false);
    
    QString message = success ? "Flashing completed successfully!" : "Flashing failed!";
    m_statusBar->showMessage(message, 5000);
    LOG_INFO("Flashing completed: " + message);
    
    emit flashCompleted(success);
}

void ModernMainWindow::showDashboard() { m_tabWidget->setCurrentWidget(m_dashboard.data()); }
void ModernMainWindow::showFlasher() { m_tabWidget->setCurrentWidget(m_flasher.data()); }
void ModernMainWindow::showAdvancedOptions() { m_tabWidget->setCurrentWidget(m_advancedOptions.data()); }
void ModernMainWindow::showLogViewer() { m_logViewer->show(); m_logViewer->raise(); }
void ModernMainWindow::showBackupRestore() { m_tabWidget->setCurrentWidget(m_backupRestore.data()); }
void ModernMainWindow::showMultiFlashManager() { m_tabWidget->setCurrentWidget(m_multiFlashManager.data()); }
void ModernMainWindow::showMemoryBrowser() { m_tabWidget->setCurrentWidget(m_memoryBrowser.data()); }
void ModernMainWindow::showScatterEditor() { m_tabWidget->setCurrentWidget(m_scatterEditor.data()); }

void ModernMainWindow::showSettings()
{
    if (!m_settingsDialog->isVisible()) {
        m_settingsDialog->show();
        m_settingsDialog->raise();
    }
}

void ModernMainWindow::showAbout()
{
    if (!m_aboutDialog->isVisible()) {
        m_aboutDialog->show();
        m_aboutDialog->raise();
    }
}

void ModernMainWindow::showConnectionWizard()
{
    if (!m_connectionWizard->isVisible()) {
        m_connectionWizard->show();
        m_connectionWizard->raise();
    }
}

void ModernMainWindow::checkForUpdates()
{
    UpdateChecker checker(this);
    connect(&checker, &UpdateChecker::updateAvailable, [this](const QString& version) {
        QMessageBox::information(this, "Update Available", 
                                "A new version is available: " + version + "\n\n"
                                "Would you like to download it now?");
    });
    connect(&checker, &UpdateChecker::noUpdateAvailable, [this]() {
        QMessageBox::information(this, "Up to Date", 
                                "Your version is up to date!");
    });
    checker.check();
}

void ModernMainWindow::toggleDarkTheme(bool enabled)
{
    m_darkThemeEnabled = enabled;
    setupTheme();
    LOG_INFO("Dark theme " + QString(enabled ? "enabled" : "disabled"));
}

void ModernMainWindow::exitApplication()
{
    if (QMessageBox::question(this, "Exit", 
                             "Are you sure you want to exit MaxRegner Flash Tool?",
                             QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        close();
    }
}

void ModernMainWindow::closeEvent(QCloseEvent *event)
{
    if (m_flasher->isFlashing()) {
        if (QMessageBox::question(this, "Operation in Progress", 
                                 "A flashing operation is in progress.\n\n"
                                 "Are you sure you want to exit?",
                                 QMessageBox::Yes | QMessageBox::No) == QMessageBox::No) {
            event->ignore();
            return;
        }
    }
    
    saveSettings();
    event->accept();
}

void ModernMainWindow::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasUrls()) {
        event->acceptProposedAction();
    }
}

void ModernMainWindow::dropEvent(QDropEvent *event)
{
    foreach (const QUrl &url, event->mimeData()->urls()) {
        QString filePath = url.toLocalFile();
        if (filePath.endsWith(".txt", Qt::CaseInsensitive) || 
            filePath.endsWith(".scatter", Qt::CaseInsensitive)) {
            m_scatterEditor->loadFile(filePath);
            showScatterEditor();
            break;
        }
    }
    event->acceptProposedAction();
}
