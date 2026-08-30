#include "BackupRestore.h"
#include "../Core/BackupManager.h"
#include "../Core/RestoreManager.h"
#include "../Utils/Logger.h"
#include "../Settings/AppSettings.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGridLayout>
#include <QHeaderView>
#include <QDragEnterEvent>
#include <QMimeData>

BackupRestore::BackupRestore(QWidget *parent) :
    QWidget(parent),
    m_tabWidget(new QTabWidget(this)),
    m_backupTab(new QWidget(this)),
    m_restoreTab(new QWidget(this)),
    m_manageTab(new QWidget(this)),
    m_backupOptionsGroup(new QGroupBox("Backup Options", this)),
    m_partitionSelectionGroup(new QGroupBox("Partition Selection", this)),
    m_progressGroup(new QGroupBox("Progress", this)),
    m_backupPathEdit(new QLineEdit(this)),
    m_backupPathBrowseButton(new QToolButton(this)),
    m_compressionCheck(new QCheckBox("Enable compression", this)),
    m_autoBackupCheck(new QCheckBox("Enable auto backup", this)),
    m_backupBeforeFlashCheck(new QCheckBox("Backup before flash", this)),
    m_partitionTree(new QTreeWidget(this)),
    m_selectAllButton(new QPushButton("Select All", this)),
    m_deselectAllButton(new QPushButton("Deselect All", this)),
    m_startBackupButton(new QPushButton("Start Backup", this)),
    m_stopBackupButton(new QPushButton("Stop", this)),
    m_backupProgressBar(new QProgressBar(this)),
    m_backupProgressLabel(new QLabel("Progress: 0%", this)),
    m_backupStatusLabel(new QLabel("Status: Ready", this)),
    m_backupLogTextEdit(new QTextEdit(this)),
    m_restoreOptionsGroup(new QGroupBox("Restore Options", this)),
    m_restoreProgressGroup(new QGroupBox("Progress", this)),
    m_backupSelectionCombo(new QComboBox(this)),
    m_refreshBackupListButton(new QPushButton("Refresh", this)),
    m_backupInfoTextEdit(new QTextEdit(this)),
    m_startRestoreButton(new QPushButton("Start Restore", this)),
    m_stopRestoreButton(new QPushButton("Stop", this)),
    m_restoreProgressBar(new QProgressBar(this)),
    m_restoreProgressLabel(new QLabel("Progress: 0%", this)),
    m_restoreStatusLabel(new QLabel("Status: Ready", this)),
    m_restoreLogTextEdit(new QTextEdit(this)),
    m_manageOptionsGroup(new QGroupBox("Backup Management", this)),
    m_backupListTree(new QTreeWidget(this)),
    m_deleteBackupButton(new QPushButton("Delete Selected", this)),
    m_viewBackupInfoButton(new QPushButton("View Info", this)),
    m_backupDetailsTextEdit(new QTextEdit(this)),
    m_backingUp(false),
    m_restoring(false),
    m_backupPath(QDir::homePath() + "/FlashToolBackups"),
    m_compressionEnabled(true),
    m_autoBackupEnabled(false),
    m_backupBeforeFlashEnabled(false),
    m_backupManager(new BackupManager(this)),
    m_restoreManager(new RestoreManager(this))
{
    setupUI();
    setupConnections();
    setupStyles();
    
    LOG_INFO("BackupRestore widget initialized");
}

BackupRestore::~BackupRestore()
{
    LOG_INFO("BackupRestore widget destroyed");
}

void BackupRestore::setupUI()
{
    // Setup main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(8, 8, 8, 8);
    mainLayout->setSpacing(8);
    
    // Setup tab widget
    m_tabWidget->setTabPosition(QTabWidget::North);
    m_tabWidget->setTabShape(QTabWidget::Rounded);
    m_tabWidget->setDocumentMode(true);
    
    // Backup Tab
    setupBackupTab();
    
    // Restore Tab
    setupRestoreTab();
    
    // Manage Tab
    setupManageTab();
    
    // Add tabs
    m_tabWidget->addTab(m_backupTab, QIcon(":/images/backup.png"), "Backup");
    m_tabWidget->addTab(m_restoreTab, QIcon(":/images/restore.png"), "Restore");
    m_tabWidget->addTab(m_manageTab, QIcon(":/images/manage.png"), "Manage");
    
    mainLayout->addWidget(m_tabWidget);
}

void BackupRestore::setupBackupTab()
{
    QVBoxLayout *backupLayout = new QVBoxLayout(m_backupTab);
    backupLayout->setContentsMargins(4, 4, 4, 4);
    backupLayout->setSpacing(8);
    
    // Backup options
    QVBoxLayout *optionsLayout = new QVBoxLayout(m_backupOptionsGroup);
    
    QFormLayout *formLayout = new QFormLayout();
    formLayout->setVerticalSpacing(8);
    formLayout->setHorizontalSpacing(12);
    
    QHBoxLayout *pathLayout = new QHBoxLayout();
    m_backupPathEdit->setPlaceholderText("Backup directory path...");
    m_backupPathBrowseButton->setText("...");
    pathLayout->addWidget(m_backupPathEdit, 1);
    pathLayout->addWidget(m_backupPathBrowseButton);
    
    formLayout->addRow("Backup Path:", pathLayout);
    formLayout->addRow(m_compressionCheck);
    formLayout->addRow(m_autoBackupCheck);
    formLayout->addRow(m_backupBeforeFlashCheck);
    
    optionsLayout->addLayout(formLayout);
    
    // Partition selection
    QVBoxLayout *partitionLayout = new QVBoxLayout(m_partitionSelectionGroup);
    
    // Setup partition tree
    m_partitionTree->setHeaderLabels({"Select", "Partition", "Size", "Type"});
    m_partitionTree->header()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_partitionTree->header()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_partitionTree->header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_partitionTree->header()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    
    // Add some example partitions (in a real app, these would be detected from the device)
    QStringList partitions = {
        "boot", "recovery", "system", "data", "cache", "vendor", "persist", "modem", "efs"
    };
    
    for (const QString& partition : partitions) {
        QTreeWidgetItem *item = new QTreeWidgetItem(m_partitionTree);
        item->setText(1, partition);
        item->setText(2, "1GB");
        item->setText(3, "ext4");
        item->setCheckState(0, Qt::Unchecked);
    }
    
    partitionLayout->addWidget(m_partitionTree);
    
    QHBoxLayout *selectionButtonLayout = new QHBoxLayout();
    selectionButtonLayout->addWidget(m_selectAllButton);
    selectionButtonLayout->addWidget(m_deselectAllButton);
    selectionButtonLayout->addStretch();
    
    partitionLayout->addLayout(selectionButtonLayout);
    
    // Progress group
    QVBoxLayout *progressLayout = new QVBoxLayout(m_progressGroup);
    progressLayout->addWidget(m_backupStatusLabel);
    progressLayout->addWidget(m_backupProgressBar);
    progressLayout->addWidget(m_backupProgressLabel);
    
    // Log area
    m_backupLogTextEdit->setReadOnly(true);
    m_backupLogTextEdit->setMaximumHeight(100);
    
    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_startBackupButton);
    buttonLayout->addWidget(m_stopBackupButton);
    buttonLayout->addStretch();
    
    // Add to backup layout
    backupLayout->addWidget(m_backupOptionsGroup);
    backupLayout->addWidget(m_partitionSelectionGroup);
    backupLayout->addWidget(m_progressGroup);
    backupLayout->addWidget(m_backupLogTextEdit);
    backupLayout->addLayout(buttonLayout);
    
    // Setup initial state
    m_stopBackupButton->setEnabled(false);
    m_backupProgressBar->setValue(0);
}

void BackupRestore::setupRestoreTab()
{
    QVBoxLayout *restoreLayout = new QVBoxLayout(m_restoreTab);
    restoreLayout->setContentsMargins(4, 4, 4, 4);
    restoreLayout->setSpacing(8);
    
    // Restore options
    QVBoxLayout *optionsLayout = new QVBoxLayout(m_restoreOptionsGroup);
    
    QFormLayout *formLayout = new QFormLayout();
    formLayout->setVerticalSpacing(8);
    formLayout->setHorizontalSpacing(12);
    
    formLayout->addRow("Backup:", m_backupSelectionCombo);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_refreshBackupListButton);
    buttonLayout->addStretch();
    formLayout->addRow(buttonLayout);
    
    m_backupInfoTextEdit->setReadOnly(true);
    m_backupInfoTextEdit->setMaximumHeight(150);
    formLayout->addRow("Backup Info:", m_backupInfoTextEdit);
    
    optionsLayout->addLayout(formLayout);
    
    // Progress group
    QVBoxLayout *progressLayout = new QVBoxLayout(m_restoreProgressGroup);
    progressLayout->addWidget(m_restoreStatusLabel);
    progressLayout->addWidget(m_restoreProgressBar);
    progressLayout->addWidget(m_restoreProgressLabel);
    
    // Log area
    m_restoreLogTextEdit->setReadOnly(true);
    m_restoreLogTextEdit->setMaximumHeight(100);
    
    // Buttons
    QHBoxLayout *restoreButtonLayout = new QHBoxLayout();
    restoreButtonLayout->addWidget(m_startRestoreButton);
    restoreButtonLayout->addWidget(m_stopRestoreButton);
    restoreButtonLayout->addStretch();
    
    // Add to restore layout
    restoreLayout->addWidget(m_restoreOptionsGroup);
    restoreLayout->addWidget(m_restoreProgressGroup);
    restoreLayout->addWidget(m_restoreLogTextEdit);
    restoreLayout->addLayout(restoreButtonLayout);
    
    // Setup initial state
    m_stopRestoreButton->setEnabled(false);
    m_restoreProgressBar->setValue(0);
    
    // Refresh backup list
    refreshBackupList();
}

void BackupRestore::setupManageTab()
{
    QVBoxLayout *manageLayout = new QVBoxLayout(m_manageTab);
    manageLayout->setContentsMargins(4, 4, 4, 4);
    manageLayout->setSpacing(8);
    
    // Manage options
    QVBoxLayout *optionsLayout = new QVBoxLayout(m_manageOptionsGroup);
    
    // Setup backup list tree
    m_backupListTree->setHeaderLabels({"Backup Name", "Date", "Size", "Partitions"});
    m_backupListTree->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_backupListTree->header()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_backupListTree->header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_backupListTree->header()->setSectionResizeMode(3, QHeaderView::Stretch);
    
    optionsLayout->addWidget(m_backupListTree);
    
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_deleteBackupButton);
    buttonLayout->addWidget(m_viewBackupInfoButton);
    buttonLayout->addStretch();
    optionsLayout->addLayout(buttonLayout);
    
    // Backup details
    m_backupDetailsTextEdit->setReadOnly(true);
    
    // Add to manage layout
    manageLayout->addWidget(m_manageOptionsGroup);
    manageLayout->addWidget(m_backupDetailsTextEdit);
    
    // Refresh backup list
    refreshBackupList();
}

void BackupRestore::setupConnections()
{
    // Backup tab connections
    connect(m_backupPathBrowseButton, &QToolButton::clicked, this, &BackupRestore::onBackupPathBrowse);
    connect(m_backupPathEdit, &QLineEdit::textChanged, this, &BackupRestore::onBackupPathChanged);
    connect(m_compressionCheck, &QCheckBox::toggled, this, &BackupRestore::onCompressionChanged);
    connect(m_autoBackupCheck, &QCheckBox::toggled, this, &BackupRestore::onAutoBackupChanged);
    connect(m_backupBeforeFlashCheck, &QCheckBox::toggled, this, &BackupRestore::onBackupBeforeFlashChanged);
    connect(m_selectAllButton, &QPushButton::clicked, [this]() {
        for (int i = 0; i < m_partitionTree->topLevelItemCount(); ++i) {
            QTreeWidgetItem *item = m_partitionTree->topLevelItem(i);
            item->setCheckState(0, Qt::Checked);
        }
    });
    connect(m_deselectAllButton, &QPushButton::clicked, [this]() {
        for (int i = 0; i < m_partitionTree->topLevelItemCount(); ++i) {
            QTreeWidgetItem *item = m_partitionTree->topLevelItem(i);
            item->setCheckState(0, Qt::Unchecked);
        }
    });
    connect(m_startBackupButton, &QPushButton::clicked, this, &BackupRestore::onStartBackup);
    connect(m_stopBackupButton, &QPushButton::clicked, this, &BackupRestore::onStopBackup);
    
    // Restore tab connections
    connect(m_backupSelectionCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &BackupRestore::onBackupSelectionChanged);
    connect(m_refreshBackupListButton, &QPushButton::clicked, this, &BackupRestore::onRefreshBackupList);
    connect(m_startRestoreButton, &QPushButton::clicked, this, &BackupRestore::onStartRestore);
    connect(m_stopRestoreButton, &QPushButton::clicked, this, &BackupRestore::onStopRestore);
    
    // Manage tab connections
    connect(m_deleteBackupButton, &QPushButton::clicked, this, &BackupRestore::onDeleteBackup);
    connect(m_viewBackupInfoButton, &QPushButton::clicked, [this]() {
        QTreeWidgetItem *item = m_backupListTree->currentItem();
        if (item) {
            QString backupName = item->text(0);
            QString info = getBackupInfo(backupName);
            m_backupDetailsTextEdit->setPlainText(info);
        }
    });
    connect(m_backupListTree, &QTreeWidget::currentItemChanged, [this](QTreeWidgetItem *current, QTreeWidgetItem *previous) {
        Q_UNUSED(previous);
        if (current) {
            QString backupName = current->text(0);
            QString info = getBackupInfo(backupName);
            m_backupDetailsTextEdit->setPlainText(info);
        }
    });
    
    // Backup manager connections
    connect(m_backupManager.data(), &BackupManager::backupProgress, 
            this, &BackupRestore::onBackupProgressUpdated);
    connect(m_backupManager.data(), &BackupManager::backupStatus, 
            this, &BackupRestore::onBackupStatusUpdated);
    
    // Restore manager connections
    connect(m_restoreManager.data(), &RestoreManager::restoreProgress, 
            this, &BackupRestore::onRestoreProgressUpdated);
    connect(m_restoreManager.data(), &RestoreManager::restoreStatus, 
            this, &BackupRestore::onRestoreStatusUpdated);
}

void BackupRestore::setupStyles()
{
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
        "QLineEdit, QComboBox { "
        "    background: #333; "
        "    color: #fff; "
        "    border: 1px solid #666; "
        "    padding: 4px 8px; "
        "    border-radius: 4px; "
        "} "
        "QCheckBox { "
        "    color: #fff; "
        "    spacing: 4px; "
        "} "
        "QCheckBox::indicator { "
        "    width: 16px; "
        "    height: 16px; "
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
        "QTextEdit { "
        "    background: #1e1e1e; "
        "    color: #fff; "
        "    border: 1px solid #444; "
        "    padding: 4px; "
        "} "
        "QToolButton { "
        "    background: #444; "
        "    color: #fff; "
        "    border: 1px solid #666; "
        "    padding: 4px 8px; "
        "    border-radius: 4px; "
        "} "
        "QTreeWidget { "
        "    background: #2b2b2b; "
        "    color: #fff; "
        "    border: 1px solid #444; "
        "} "
        "QTreeWidget::item { "
        "    padding: 4px; "
        "} "
        "QTreeWidget::item:selected { "
        "    background: #00aaff; "
        "    color: #000; "
        "} "
        "QHeaderView::section { "
        "    background: #444; "
        "    color: #fff; "
        "    padding: 4px; "
        "    border: 1px solid #666; "
        "} "
        "QTabWidget::pane { "
        "    background: #2b2b2b; "
        "    border: 1px solid #444; "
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
        "}";
    
    setStyleSheet(styleSheet);
}

bool BackupRestore::startBackup(const QStringList& partitions)
{
    if (m_backingUp) {
        QMessageBox::warning(this, "Backup in Progress", "A backup is already in progress!");
        return false;
    }
    
    if (partitions.isEmpty()) {
        QMessageBox::warning(this, "No Partitions", "Please select at least one partition to backup!");
        return false;
    }
    
    // Create backup directory if it doesn't exist
    QDir dir(m_backupPath);
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            QMessageBox::critical(this, "Error", "Failed to create backup directory!");
            return false;
        }
    }
    
    // Generate backup name with timestamp
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    QString backupName = "backup_" + timestamp;
    
    // Start backup
    m_backingUp = true;
    m_startBackupButton->setEnabled(false);
    m_stopBackupButton->setEnabled(true);
    
    emit backupStarted();
    m_backupLogTextEdit->append("Starting backup...");
    
    bool success = m_backupManager->startBackup(m_backupPath, backupName, partitions, m_compressionEnabled);
    
    if (!success) {
        m_backingUp = false;
        m_startBackupButton->setEnabled(true);
        m_stopBackupButton->setEnabled(false);
        QMessageBox::critical(this, "Backup Error", m_backupManager->getLastError());
    }
    
    return success;
}

bool BackupRestore::stopBackup()
{
    if (!m_backingUp) {
        return false;
    }
    
    bool success = m_backupManager->stopBackup();
    
    if (success) {
        m_backingUp = false;
        m_startBackupButton->setEnabled(true);
        m_stopBackupButton->setEnabled(false);
        emit backupCompleted(false, "Backup stopped by user");
    }
    
    return success;
}

bool BackupRestore::isBackingUp() const
{
    return m_backingUp;
}

bool BackupRestore::startRestore(const QString& backupFile)
{
    if (m_restoring) {
        QMessageBox::warning(this, "Restore in Progress", "A restore is already in progress!");
        return false;
    }
    
    if (backupFile.isEmpty()) {
        QMessageBox::warning(this, "No Backup", "Please select a backup to restore!");
        return false;
    }
    
    // Start restore
    m_restoring = true;
    m_startRestoreButton->setEnabled(false);
    m_stopRestoreButton->setEnabled(true);
    
    emit restoreStarted();
    m_restoreLogTextEdit->append("Starting restore...");
    
    bool success = m_restoreManager->startRestore(backupFile);
    
    if (!success) {
        m_restoring = false;
        m_startRestoreButton->setEnabled(true);
        m_stopRestoreButton->setEnabled(false);
        QMessageBox::critical(this, "Restore Error", m_restoreManager->getLastError());
    }
    
    return success;
}

bool BackupRestore::stopRestore()
{
    if (!m_restoring) {
        return false;
    }
    
    bool success = m_restoreManager->stopRestore();
    
    if (success) {
        m_restoring = false;
        m_startRestoreButton->setEnabled(true);
        m_stopRestoreButton->setEnabled(false);
        emit restoreCompleted(false, "Restore stopped by user");
    }
    
    return success;
}

bool BackupRestore::isRestoring() const
{
    return m_restoring;
}

QStringList BackupRestore::getBackupList() const
{
    return m_backupManager->getBackupList(m_backupPath);
}

bool BackupRestore::deleteBackup(const QString& backupName)
{
    if (backupName.isEmpty()) {
        return false;
    }
    
    if (QMessageBox::question(this, "Delete Backup", 
                             "Are you sure you want to delete backup: " + backupName + "?",
                             QMessageBox::Yes | QMessageBox::No) == QMessageBox::No) {
        return false;
    }
    
    bool success = m_backupManager->deleteBackup(m_backupPath, backupName);
    
    if (success) {
        refreshBackupList();
    } else {
        QMessageBox::critical(this, "Error", m_backupManager->getLastError());
    }
    
    return success;
}

QString BackupRestore::getBackupInfo(const QString& backupName) const
{
    return m_backupManager->getBackupInfo(m_backupPath, backupName);
}

void BackupRestore::setBackupPath(const QString& path)
{
    m_backupPath = path;
    m_backupPathEdit->setText(path);
}

void BackupRestore::setCompressionEnabled(bool enabled)
{
    m_compressionEnabled = enabled;
    m_compressionCheck->setChecked(enabled);
}

void BackupRestore::setAutoBackup(bool enabled)
{
    m_autoBackupEnabled = enabled;
    m_autoBackupCheck->setChecked(enabled);
}

void BackupRestore::setBackupBeforeFlash(bool enabled)
{
    m_backupBeforeFlashEnabled = enabled;
    m_backupBeforeFlashCheck->setChecked(enabled);
}

QString BackupRestore::getBackupPath() const { return m_backupPath; }
bool BackupRestore::isCompressionEnabled() const { return m_compressionEnabled; }
bool BackupRestore::isAutoBackupEnabled() const { return m_autoBackupEnabled; }
bool BackupRestore::isBackupBeforeFlashEnabled() const { return m_backupBeforeFlashEnabled; }

void BackupRestore::onBackupPathBrowse()
{
    QString dirPath = QFileDialog::getExistingDirectory(this, "Select Backup Directory", 
                                                         QDir::homePath());
    if (!dirPath.isEmpty()) {
        setBackupPath(dirPath);
    }
}

void BackupRestore::onBackupPathChanged(const QString& text)
{
    m_backupPath = text;
}

void BackupRestore::onStartBackup()
{
    // Get selected partitions
    QStringList partitions;
    for (int i = 0; i < m_partitionTree->topLevelItemCount(); ++i) {
        QTreeWidgetItem *item = m_partitionTree->topLevelItem(i);
        if (item->checkState(0) == Qt::Checked) {
            partitions << item->text(1);
        }
    }
    
    if (partitions.isEmpty()) {
        QMessageBox::warning(this, "No Partitions", "Please select at least one partition to backup!");
        return;
    }
    
    startBackup(partitions);
}

void BackupRestore::onStopBackup()
{
    stopBackup();
}

void BackupRestore::onStartRestore()
{
    QString backupName = m_backupSelectionCombo->currentText();
    if (backupName.isEmpty()) {
        QMessageBox::warning(this, "No Backup", "Please select a backup to restore!");
        return;
    }
    
    QString backupPath = m_backupPath + "/" + backupName;
    startRestore(backupPath);
}

void BackupRestore::onStopRestore()
{
    stopRestore();
}

void BackupRestore::onCompressionChanged(bool checked)
{
    setCompressionEnabled(checked);
}

void BackupRestore::onAutoBackupChanged(bool checked)
{
    setAutoBackup(checked);
}

void BackupRestore::onBackupBeforeFlashChanged(bool checked)
{
    setBackupBeforeFlash(checked);
}

void BackupRestore::onBackupSelectionChanged()
{
    QString backupName = m_backupSelectionCombo->currentText();
    if (!backupName.isEmpty()) {
        QString info = getBackupInfo(backupName);
        m_backupInfoTextEdit->setPlainText(info);
    }
}

void BackupRestore::onDeleteBackup()
{
    QTreeWidgetItem *item = m_backupListTree->currentItem();
    if (item) {
        QString backupName = item->text(0);
        deleteBackup(backupName);
    }
}

void BackupRestore::onRefreshBackupList()
{
    refreshBackupList();
}

void BackupRestore::refreshBackupList()
{
    // Clear current items
    m_backupSelectionCombo->clear();
    m_backupListTree->clear();
    
    // Get backup list
    QStringList backups = getBackupList();
    
    // Add to combo box
    for (const QString& backup : backups) {
        m_backupSelectionCombo->addItem(backup);
    }
    
    // Add to tree widget
    for (const QString& backup : backups) {
        QString info = getBackupInfo(backup);
        QStringList infoParts = info.split("\n");
        
        QTreeWidgetItem *item = new QTreeWidgetItem(m_backupListTree);
        item->setText(0, backup);
        
        // Extract date from info
        QString date = "Unknown";
        for (const QString& part : infoParts) {
            if (part.startsWith("Date:")) {
                date = part.mid(5).trimmed();
                break;
            }
        }
        item->setText(1, date);
        
        // Extract size from info
        QString size = "Unknown";
        for (const QString& part : infoParts) {
            if (part.startsWith("Size:")) {
                size = part.mid(5).trimmed();
                break;
            }
        }
        item->setText(2, size);
        
        // Extract partitions from info
        QString partitions = "Unknown";
        for (const QString& part : infoParts) {
            if (part.startsWith("Partitions:")) {
                partitions = part.mid(11).trimmed();
                break;
            }
        }
        item->setText(3, partitions);
    }
    
    emit backupListUpdated();
}

void BackupRestore::onBackupProgressUpdated(int percent)
{
    m_backupProgressBar->setValue(percent);
    m_backupProgressLabel->setText("Progress: " + QString::number(percent) + "%");
    emit backupProgress(percent);
}

void BackupRestore::onBackupStatusUpdated(const QString& status)
{
    m_backupStatusLabel->setText("Status: " + status);
    m_backupLogTextEdit->append(status);
    emit backupStatus(status);
}

void BackupRestore::onRestoreProgressUpdated(int percent)
{
    m_restoreProgressBar->setValue(percent);
    m_restoreProgressLabel->setText("Progress: " + QString::number(percent) + "%");
    emit restoreProgress(percent);
}

void BackupRestore::onRestoreStatusUpdated(const QString& status)
{
    m_restoreStatusLabel->setText("Status: " + status);
    m_restoreLogTextEdit->append(status);
    emit restoreStatus(status);
}

void BackupRestore::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasUrls()) {
        event->acceptProposedAction();
    }
}

void BackupRestore::dropEvent(QDropEvent *event)
{
    foreach (const QUrl &url, event->mimeData()->urls()) {
        QString filePath = url.toLocalFile();
        if (filePath.endsWith(".zip", Qt::CaseInsensitive) || 
            filePath.endsWith(".tar", Qt::CaseInsensitive) ||
            filePath.endsWith(".tgz", Qt::CaseInsensitive)) {
            // Handle backup file drop
            m_backupSelectionCombo->addItem(filePath);
            m_backupSelectionCombo->setCurrentText(filePath);
            break;
        }
    }
    event->acceptProposedAction();
}
