#include "DashboardWidget.h"
#include "DeviceInfoPanel.h"
#include "QuickActions.h"
#include "StatisticsWidget.h"
#include "../Utils/Logger.h"
#include <QPainter>
#include <QStyle>
#include <QStyleOption>

DashboardWidget::DashboardWidget(QWidget *parent) :
    QWidget(parent),
    m_deviceInfoPanel(new DeviceInfoPanel(this)),
    m_quickActions(new QuickActions(this)),
    m_statisticsWidget(new StatisticsWidget(this)),
    m_mainLayout(new QVBoxLayout(this)),
    m_topLayout(new QHBoxLayout()),
    m_bottomLayout(new QHBoxLayout()),
    m_leftLayout(new QVBoxLayout()),
    m_rightLayout(new QVBoxLayout()),
    m_connectionGroup(new QGroupBox("Connection", this)),
    m_quickActionsGroup(new QGroupBox("Quick Actions", this)),
    m_statisticsGroup(new QGroupBox("Statistics", this)),
    m_statusGroup(new QGroupBox("Status", this)),
    m_connectionStatusLabel(new QLabel("Disconnected", this)),
    m_connectionStatusIcon(new QLabel(this)),
    m_flashStatusLabel(new QLabel("Ready", this)),
    m_progressLabel(new QLabel("Progress: 0%", this)),
    m_progressBar(new QProgressBar(this)),
    m_connectButton(new QPushButton("Connect", this)),
    m_disconnectButton(new QPushButton("Disconnect", this)),
    m_flashButton(new QPushButton("Start Flashing", this)),
    m_settingsButton(new QPushButton("Settings", this)),
    m_connected(false),
    m_flashing(false),
    m_progress(0)
{
    setupUI();
    setupConnections();
    setupStyles();
    
    LOG_INFO("DashboardWidget initialized");
}

DashboardWidget::~DashboardWidget()
{
    LOG_INFO("DashboardWidget destroyed");
}

void DashboardWidget::setupUI()
{
    // Setup main layout
    m_mainLayout->setContentsMargins(8, 8, 8, 8);
    m_mainLayout->setSpacing(8);
    
    // Top section (Connection and Status)
    m_topLayout->setSpacing(8);
    
    // Connection group
    QVBoxLayout *connectionLayout = new QVBoxLayout(m_connectionGroup);
    
    QHBoxLayout *statusLayout = new QHBoxLayout();
    m_connectionStatusIcon->setPixmap(QPixmap(":/images/disconnect.png").scaled(16, 16));
    statusLayout->addWidget(m_connectionStatusIcon);
    statusLayout->addWidget(m_connectionStatusLabel);
    statusLayout->addStretch();
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_connectButton);
    buttonLayout->addWidget(m_disconnectButton);
    buttonLayout->addStretch();
    
    connectionLayout->addLayout(statusLayout);
    connectionLayout->addLayout(buttonLayout);
    
    // Status group
    QVBoxLayout *statusLayoutV = new QVBoxLayout(m_statusGroup);
    statusLayoutV->addWidget(m_flashStatusLabel);
    statusLayoutV->addWidget(m_progressLabel);
    statusLayoutV->addWidget(m_progressBar);
    
    m_topLayout->addWidget(m_connectionGroup, 1);
    m_topLayout->addWidget(m_statusGroup, 2);
    
    // Bottom section (Device Info, Quick Actions, Statistics)
    m_bottomLayout->setSpacing(8);
    
    // Left side (Device Info)
    m_leftLayout->setSpacing(8);
    m_leftLayout->addWidget(m_deviceInfoPanel.data());
    m_leftLayout->addStretch();
    
    // Right side (Quick Actions and Statistics)
    m_rightLayout->setSpacing(8);
    m_rightLayout->addWidget(m_quickActionsGroup);
    
    QVBoxLayout *quickActionsLayout = new QVBoxLayout(m_quickActionsGroup);
    quickActionsLayout->addWidget(m_quickActions.data());
    
    m_rightLayout->addWidget(m_statisticsGroup);
    
    QVBoxLayout *statisticsLayout = new QVBoxLayout(m_statisticsGroup);
    statisticsLayout->addWidget(m_statisticsWidget.data());
    
    m_bottomLayout->addLayout(m_leftLayout, 1);
    m_bottomLayout->addLayout(m_rightLayout, 1);
    
    // Add to main layout
    m_mainLayout->addLayout(m_topLayout);
    m_mainLayout->addLayout(m_bottomLayout);
    
    // Setup initial state
    m_disconnectButton->setEnabled(false);
    m_flashButton->setEnabled(false);
    m_progressBar->setValue(0);
    m_progressBar->setTextVisible(true);
}

void DashboardWidget::setupConnections()
{
    connect(m_connectButton, &QPushButton::clicked, this, &DashboardWidget::onConnectClicked);
    connect(m_disconnectButton, &QPushButton::clicked, this, &DashboardWidget::onDisconnectClicked);
    connect(m_flashButton, &QPushButton::clicked, this, &DashboardWidget::onFlashClicked);
    connect(m_settingsButton, &QPushButton::clicked, this, &DashboardWidget::onSettingsClicked);
    
    // Connect quick actions
    connect(m_quickActions.data(), &QuickActions::deviceInfoRequested, 
            this, &DashboardWidget::onDeviceInfoClicked);
    connect(m_quickActions.data(), &QuickActions::backupRequested, 
            this, &DashboardWidget::onBackupClicked);
    connect(m_quickActions.data(), &QuickActions::restoreRequested, 
            this, &DashboardWidget::onRestoreClicked);
}

void DashboardWidget::setupStyles()
{
    // Connection status styles
    QString styleSheet = 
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
        "}";
    
    setStyleSheet(styleSheet);
}

void DashboardWidget::updateDeviceInfo(const QString& deviceInfo)
{
    m_deviceInfoPanel->updateDeviceInfo(deviceInfo);
}

void DashboardWidget::updateConnectionStatus(bool connected)
{
    m_connected = connected;
    
    if (connected) {
        m_connectionStatusLabel->setText("Connected");
        m_connectionStatusIcon->setPixmap(QPixmap(":/images/connect.png").scaled(16, 16));
        m_connectButton->setEnabled(false);
        m_disconnectButton->setEnabled(true);
        m_flashButton->setEnabled(true);
    } else {
        m_connectionStatusLabel->setText("Disconnected");
        m_connectionStatusIcon->setPixmap(QPixmap(":/images/disconnect.png").scaled(16, 16));
        m_connectButton->setEnabled(true);
        m_disconnectButton->setEnabled(false);
        m_flashButton->setEnabled(false);
    }
}

void DashboardWidget::updateFlashStatus(const QString& status)
{
    m_flashStatusLabel->setText(status);
}

void DashboardWidget::updateProgress(int percent)
{
    m_progress = percent;
    m_progressBar->setValue(percent);
    m_progressLabel->setText("Progress: " + QString::number(percent) + "%");
}

void DashboardWidget::updateStatistics()
{
    m_statisticsWidget->updateStatistics();
}

void DashboardWidget::addQuickAction(const QString& name, const QIcon& icon, const QObject* receiver, const char* slot)
{
    m_quickActions->addAction(name, icon, receiver, slot);
}

void DashboardWidget::onConnectClicked()
{
    emit connectRequested();
}

void DashboardWidget::onDisconnectClicked()
{
    emit disconnectRequested();
}

void DashboardWidget::onFlashClicked()
{
    emit flashRequested();
}

void DashboardWidget::onSettingsClicked()
{
    emit settingsRequested();
}

void DashboardWidget::onDeviceInfoClicked()
{
    emit deviceInfoRequested();
}

void DashboardWidget::onBackupClicked()
{
    emit backupRequested();
}

void DashboardWidget::onRestoreClicked()
{
    emit restoreRequested();
}

void DashboardWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    // Draw a subtle background pattern
    QPainter painter(this);
    painter.setOpacity(0.1);
    
    QColor darkColor(40, 40, 40);
    QColor lightColor(60, 60, 60);
    
    for (int y = 0; y < height(); y += 20) {
        for (int x = 0; x < width(); x += 20) {
            painter.setPen((x + y) % 40 == 0 ? lightColor : darkColor);
            painter.drawPoint(x, y);
        }
    }
}
