#include "FlasherWidget.h"
#include "ScatterFileEditor.h"
#include "AdvancedOptions.h"
#include "ProgressIndicator.h"
#include "../Core/FlashEngine.h"
#include "../Utils/Logger.h"
#include "../Settings/AppSettings.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QDragEnterEvent>
#include <QMimeData>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGridLayout>

FlasherWidget::FlasherWidget(QWidget *parent) :
    QWidget(parent),
    m_tabWidget(new QTabWidget(this)),
    m_downloadTab(new QWidget(this)),
    m_formatTab(new QWidget(this)),
    m_readbackTab(new QWidget(this)),
    m_memoryTab(new QWidget(this)),
    m_advancedTab(new QWidget(this)),
    m_scatterGroup(new QGroupBox("Scatter File", this)),
    m_firmwareGroup(new QGroupBox("Firmware", this)),
    m_flashOptionsGroup(new QGroupBox("Flash Options", this)),
    m_progressGroup(new QGroupBox("Progress", this)),
    m_scatterFileEdit(new QLineEdit(this)),
    m_firmwareFolderEdit(new QLineEdit(this)),
    m_scatterBrowseButton(new QToolButton(this)),
    m_firmwareBrowseButton(new QToolButton(this)),
    m_flashModeCombo(new QComboBox(this)),
    m_flashSpeedCombo(new QComboBox(this)),
    m_verifyAfterWriteCheck(new QCheckBox("Verify after write", this)),
    m_autoRebootCheck(new QCheckBox("Auto reboot after flash", this)),
    m_formatBeforeFlashCheck(new QCheckBox("Format before flash", this)),
    m_eraseBeforeFlashCheck(new QCheckBox("Erase before flash", this)),
    m_startButton(new QPushButton("Start Flashing", this)),
    m_stopButton(new QPushButton("Stop", this)),
    m_advancedOptionsButton(new QPushButton("Advanced Options", this)),
    m_scatterEditorButton(new QPushButton("Scatter Editor", this)),
    m_progressBar(new QProgressBar(this)),
    m_progressLabel(new QLabel("Progress: 0%", this)),
    m_statusLabel(new QLabel("Status: Ready", this)),
    m_logTextEdit(new QTextEdit(this)),
    m_formatOptionsGroup(new QGroupBox("Format Options", this)),
    m_formatTypeCombo(new QComboBox(this)),
    m_formatAutoCheck(new QCheckBox("Auto format all", this)),
    m_formatManualCheck(new QCheckBox("Manual format", this)),
    m_formatAddressEdit(new QLineEdit(this)),
    m_formatSizeEdit(new QLineEdit(this)),
    m_formatStartButton(new QPushButton("Start Format", this)),
    m_readbackOptionsGroup(new QGroupBox("Readback Options", this)),
    m_readbackTypeCombo(new QComboBox(this)),
    m_readbackAddressEdit(new QLineEdit(this)),
    m_readbackSizeEdit(new QLineEdit(this)),
    m_readbackFileEdit(new QLineEdit(this)),
    m_readbackFileBrowseButton(new QToolButton(this)),
    m_readbackStartButton(new QPushButton("Start Readback", this)),
    m_memoryOptionsGroup(new QGroupBox("Memory Options", this)),
    m_memoryOperationCombo(new QComboBox(this)),
    m_memoryAddressEdit(new QLineEdit(this)),
    m_memorySizeEdit(new QLineEdit(this)),
    m_memoryFileEdit(new QLineEdit(this)),
    m_memoryFileBrowseButton(new QToolButton(this)),
    m_memoryStartButton(new QPushButton("Start Operation", this)),
    m_scatterEditor(new ScatterFileEditor(this)),
    m_advancedOptions(new AdvancedOptions(this)),
    m_progressIndicator(new ProgressIndicator(this)),
    m_flashing(false),
    m_connected(false),
    m_flashMode(0),
    m_flashSpeed(2),
    m_verifyAfterWrite(true),
    m_autoReboot(true)
{
    setupUI();
    setupConnections();
    setupStyles();
    
    LOG_INFO("FlasherWidget initialized");
}

FlasherWidget::~FlasherWidget()
{
    LOG_INFO("FlasherWidget destroyed");
}

void FlasherWidget::setupUI()
{
    // Setup main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(8, 8, 8, 8);
    mainLayout->setSpacing(8);
    
    // Setup tab widget
    m_tabWidget->setTabPosition(QTabWidget::North);
    m_tabWidget->setTabShape(QTabWidget::Rounded);
    m_tabWidget->setDocumentMode(true);
    
    // Download Tab
    setupDownloadTab();
    
    // Format Tab
    setupFormatTab();
    
    // Readback Tab
    setupReadbackTab();
    
    // Memory Tab
    setupMemoryTab();
    
    // Advanced Tab
    setupAdvancedTab();
    
    // Add tabs
    m_tabWidget->addTab(m_downloadTab, QIcon(":/images/flash.png"), "Download");
    m_tabWidget->addTab(m_formatTab, QIcon(":/images/format.png"), "Format");
    m_tabWidget->addTab(m_readbackTab, QIcon(":/images/readback.png"), "Readback");
    m_tabWidget->addTab(m_memoryTab, QIcon(":/images/memory.png"), "Memory");
    m_tabWidget->addTab(m_advancedTab, QIcon(":/images/advanced.png"), "Advanced");
    
    mainLayout->addWidget(m_tabWidget);
}

void FlasherWidget::setupDownloadTab()
{
    QVBoxLayout *downloadLayout = new QVBoxLayout(m_downloadTab);
    downloadLayout->setContentsMargins(4, 4, 4, 4);
    downloadLayout->setSpacing(8);
    
    // Scatter file group
    QVBoxLayout *scatterLayout = new QVBoxLayout(m_scatterGroup);
    QHBoxLayout *scatterFileLayout = new QHBoxLayout();
    m_scatterFileEdit->setPlaceholderText("Select scatter file...");
    m_scatterBrowseButton->setText("...");
    scatterFileLayout->addWidget(m_scatterFileEdit, 1);
    scatterFileLayout->addWidget(m_scatterBrowseButton);
    scatterLayout->addLayout(scatterFileLayout);
    
    // Firmware group
    QVBoxLayout *firmwareLayout = new QVBoxLayout(m_firmwareGroup);
    QHBoxLayout *firmwareFolderLayout = new QHBoxLayout();
    m_firmwareFolderEdit->setPlaceholderText("Select firmware folder...");
    m_firmwareBrowseButton->setText("...");
    firmwareFolderLayout->addWidget(m_firmwareFolderEdit, 1);
    firmwareFolderLayout->addWidget(m_firmwareBrowseButton);
    firmwareLayout->addLayout(firmwareFolderLayout);
    
    // Flash options group
    QGridLayout *optionsLayout = new QGridLayout(m_flashOptionsGroup);
    optionsLayout->setVerticalSpacing(8);
    optionsLayout->setHorizontalSpacing(12);
    
    m_flashModeCombo->addItems({"Download Only", "Firmware Upgrade", "Format All + Download", "Wipe Data"});
    m_flashSpeedCombo->addItems({"Low Speed", "Normal Speed", "High Speed", "Ultra Speed", "Auto"});
    
    optionsLayout->addWidget(new QLabel("Flash Mode:"), 0, 0);
    optionsLayout->addWidget(m_flashModeCombo, 0, 1);
    optionsLayout->addWidget(new QLabel("Flash Speed:"), 1, 0);
    optionsLayout->addWidget(m_flashSpeedCombo, 1, 1);
    optionsLayout->addWidget(m_verifyAfterWriteCheck, 2, 0, 1, 2);
    optionsLayout->addWidget(m_autoRebootCheck, 3, 0, 1, 2);
    optionsLayout->addWidget(m_formatBeforeFlashCheck, 4, 0, 1, 2);
    optionsLayout->addWidget(m_eraseBeforeFlashCheck, 5, 0, 1, 2);
    
    // Progress group
    QVBoxLayout *progressLayout = new QVBoxLayout(m_progressGroup);
    progressLayout->addWidget(m_statusLabel);
    progressLayout->addWidget(m_progressBar);
    progressLayout->addWidget(m_progressLabel);
    
    // Log area
    m_logTextEdit->setReadOnly(true);
    m_logTextEdit->setMaximumHeight(100);
    
    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_startButton);
    buttonLayout->addWidget(m_stopButton);
    buttonLayout->addWidget(m_advancedOptionsButton);
    buttonLayout->addWidget(m_scatterEditorButton);
    buttonLayout->addStretch();
    
    // Add to download layout
    downloadLayout->addWidget(m_scatterGroup);
    downloadLayout->addWidget(m_firmwareGroup);
    downloadLayout->addWidget(m_flashOptionsGroup);
    downloadLayout->addWidget(m_progressGroup);
    downloadLayout->addWidget(m_logTextEdit);
    downloadLayout->addLayout(buttonLayout);
    
    // Setup initial state
    m_stopButton->setEnabled(false);
    m_startButton->setEnabled(false);
    m_progressBar->setValue(0);
}

void FlasherWidget::setupFormatTab()
{
    QVBoxLayout *formatLayout = new QVBoxLayout(m_formatTab);
    formatLayout->setContentsMargins(4, 4, 4, 4);
    formatLayout->setSpacing(8);
    
    // Format options
    QVBoxLayout *optionsLayout = new QVBoxLayout(m_formatOptionsGroup);
    
    m_formatTypeCombo->addItems({"Auto Format All", "Manual Format", "Format + Download"});
    
    QFormLayout *formatFormLayout = new QFormLayout();
    formatFormLayout->addRow("Format Type:", m_formatTypeCombo);
    formatFormLayout->addRow(m_formatAutoCheck);
    formatFormLayout->addRow(m_formatManualCheck);
    formatFormLayout->addRow("Address:", m_formatAddressEdit);
    formatFormLayout->addRow("Size (hex):", m_formatSizeEdit);
    
    optionsLayout->addLayout(formatFormLayout);
    
    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_formatStartButton);
    buttonLayout->addStretch();
    
    // Add to format layout
    formatLayout->addWidget(m_formatOptionsGroup);
    formatLayout->addLayout(buttonLayout);
    formatLayout->addStretch();
}

void FlasherWidget::setupReadbackTab()
{
    QVBoxLayout *readbackLayout = new QVBoxLayout(m_readbackTab);
    readbackLayout->setContentsMargins(4, 4, 4, 4);
    readbackLayout->setSpacing(8);
    
    // Readback options
    QVBoxLayout *optionsLayout = new QVBoxLayout(m_readbackOptionsGroup);
    
    m_readbackTypeCombo->addItems({"Readback All", "Readback by Partition", "Readback by Address"});
    
    QFormLayout *readbackFormLayout = new QFormLayout();
    readbackFormLayout->addRow("Readback Type:", m_readbackTypeCombo);
    readbackFormLayout->addRow("Address:", m_readbackAddressEdit);
    readbackFormLayout->addRow("Size (hex):", m_readbackSizeEdit);
    
    QHBoxLayout *fileLayout = new QHBoxLayout();
    m_readbackFileEdit->setPlaceholderText("Output file path...");
    m_readbackFileBrowseButton->setText("...");
    fileLayout->addWidget(m_readbackFileEdit, 1);
    fileLayout->addWidget(m_readbackFileBrowseButton);
    readbackFormLayout->addRow("Output File:", fileLayout);
    
    optionsLayout->addLayout(readbackFormLayout);
    
    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_readbackStartButton);
    buttonLayout->addStretch();
    
    // Add to readback layout
    readbackLayout->addWidget(m_readbackOptionsGroup);
    readbackLayout->addLayout(buttonLayout);
    readbackLayout->addStretch();
}

void FlasherWidget::setupMemoryTab()
{
    QVBoxLayout *memoryLayout = new QVBoxLayout(m_memoryTab);
    memoryLayout->setContentsMargins(4, 4, 4, 4);
    memoryLayout->setSpacing(8);
    
    // Memory options
    QVBoxLayout *optionsLayout = new QVBoxLayout(m_memoryOptionsGroup);
    
    m_memoryOperationCombo->addItems({"Read Memory", "Write Memory", "Erase Memory", "Verify Memory"});
    
    QFormLayout *memoryFormLayout = new QFormLayout();
    memoryFormLayout->addRow("Operation:", m_memoryOperationCombo);
    memoryFormLayout->addRow("Address:", m_memoryAddressEdit);
    memoryFormLayout->addRow("Size (hex):", m_memorySizeEdit);
    
    QHBoxLayout *fileLayout = new QHBoxLayout();
    m_memoryFileEdit->setPlaceholderText("File path...");
    m_memoryFileBrowseButton->setText("...");
    fileLayout->addWidget(m_memoryFileEdit, 1);
    fileLayout->addWidget(m_memoryFileBrowseButton);
    memoryFormLayout->addRow("File:", fileLayout);
    
    optionsLayout->addLayout(memoryFormLayout);
    
    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(m_memoryStartButton);
    buttonLayout->addStretch();
    
    // Add to memory layout
    memoryLayout->addWidget(m_memoryOptionsGroup);
    memoryLayout->addLayout(buttonLayout);
    memoryLayout->addStretch();
}

void FlasherWidget::setupAdvancedTab()
{
    QVBoxLayout *advancedLayout = new QVBoxLayout(m_advancedTab);
    advancedLayout->setContentsMargins(4, 4, 4, 4);
    advancedLayout->setSpacing(8);
    
    // This tab would contain advanced options
    // For now, we'll just add a placeholder
    QLabel *placeholder = new QLabel("Advanced options will be displayed here", this);
    placeholder->setAlignment(Qt::AlignCenter);
    
    advancedLayout->addWidget(placeholder);
    advancedLayout->addStretch();
}

void FlasherWidget::setupConnections()
{
    // Download tab connections
    connect(m_scatterBrowseButton, &QToolButton::clicked, this, &FlasherWidget::onScatterFileBrowse);
    connect(m_firmwareBrowseButton, &QToolButton::clicked, this, &FlasherWidget::onFirmwareFolderBrowse);
    connect(m_startButton, &QPushButton::clicked, this, &FlasherWidget::onStartFlashing);
    connect(m_stopButton, &QPushButton::clicked, this, &FlasherWidget::onStopFlashing);
    connect(m_flashModeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &FlasherWidget::onFlashModeChanged);
    connect(m_flashSpeedCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &FlasherWidget::onFlashSpeedChanged);
    connect(m_verifyAfterWriteCheck, &QCheckBox::toggled, this, &FlasherWidget::onVerifyAfterWriteChanged);
    connect(m_autoRebootCheck, &QCheckBox::toggled, this, &FlasherWidget::onAutoRebootChanged);
    connect(m_advancedOptionsButton, &QPushButton::clicked, this, &FlasherWidget::onShowAdvancedOptions);
    connect(m_scatterEditorButton, &QPushButton::clicked, this, &FlasherWidget::onShowScatterEditor);
    
    // Format tab connections
    connect(m_formatStartButton, &QPushButton::clicked, [this]() {
        m_logTextEdit->append("Format operation started...");
    });
    
    // Readback tab connections
    connect(m_readbackFileBrowseButton, &QToolButton::clicked, [this]() {
        QString filePath = QFileDialog::getSaveFileName(this, "Select Output File", 
                                                         QDir::homePath(), "Binary Files (*.bin);;All Files (*.*)");
        if (!filePath.isEmpty()) {
            m_readbackFileEdit->setText(filePath);
        }
    });
    
    connect(m_readbackStartButton, &QPushButton::clicked, [this]() {
        m_logTextEdit->append("Readback operation started...");
    });
    
    // Memory tab connections
    connect(m_memoryFileBrowseButton, &QToolButton::clicked, [this]() {
        QString filePath = QFileDialog::getOpenFileName(this, "Select File", 
                                                         QDir::homePath(), "Binary Files (*.bin);;All Files (*.*)");
        if (!filePath.isEmpty()) {
            m_memoryFileEdit->setText(filePath);
        }
    });
    
    connect(m_memoryStartButton, &QPushButton::clicked, [this]() {
        m_logTextEdit->append("Memory operation started...");
    });
    
    // Flash engine connections
    FlashEngine *engine = FlashEngine::instance();
    if (engine) {
        connect(engine, &FlashEngine::flashProgress, this, &FlasherWidget::onProgressUpdated);
        connect(engine, &FlashEngine::flashStatus, this, &FlasherWidget::onStatusUpdated);
    }
}

void FlasherWidget::setupStyles()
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
        "QToolButton:hover { "
        "    background: #555; "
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

bool FlasherWidget::startFlashing()
{
    if (!m_connected) {
        QMessageBox::warning(this, "Not Connected", "Please connect to a device first!");
        return false;
    }
    
    if (m_scatterFile.isEmpty()) {
        QMessageBox::warning(this, "No Scatter File", "Please select a scatter file first!");
        return false;
    }
    
    if (m_firmwareFolder.isEmpty()) {
        QMessageBox::warning(this, "No Firmware", "Please select a firmware folder first!");
        return false;
    }
    
    FlashEngine *engine = FlashEngine::instance();
    if (!engine) {
        QMessageBox::critical(this, "Error", "Flash engine not initialized!");
        return false;
    }
    
    // Set flash parameters
    engine->setScatterFile(m_scatterFile);
    engine->setFirmwareFolder(m_firmwareFolder);
    engine->setFlashMode(m_flashMode);
    engine->setFlashSpeed(m_flashSpeed);
    engine->setVerifyAfterWrite(m_verifyAfterWrite);
    engine->setAutoReboot(m_autoReboot);
    
    // Start flashing
    m_flashing = true;
    m_startButton->setEnabled(false);
    m_stopButton->setEnabled(true);
    
    emit flashStarted();
    m_logTextEdit->append("Starting flash operation...");
    
    bool success = engine->startFlash(m_scatterFile, 
                                       static_cast<FlashEngine::FlashMode>(m_flashMode),
                                       static_cast<FlashEngine::FlashSpeed>(m_flashSpeed));
    
    if (!success) {
        m_flashing = false;
        m_startButton->setEnabled(true);
        m_stopButton->setEnabled(false);
        QMessageBox::critical(this, "Flash Error", engine->getLastError());
    }
    
    return success;
}

bool FlasherWidget::stopFlashing()
{
    FlashEngine *engine = FlashEngine::instance();
    if (engine) {
        bool success = engine->stopFlash();
        if (success) {
            m_flashing = false;
            m_startButton->setEnabled(true);
            m_stopButton->setEnabled(false);
            emit flashCompleted(false);
        }
        return success;
    }
    return false;
}

bool FlasherWidget::isFlashing() const
{
    return m_flashing;
}

void FlasherWidget::loadScatterFile(const QString& filePath)
{
    m_scatterFile = filePath;
    m_scatterFileEdit->setText(filePath);
    emit scatterFileLoaded(filePath);
}

void FlasherWidget::loadFirmwareFolder(const QString& folderPath)
{
    m_firmwareFolder = folderPath;
    m_firmwareFolderEdit->setText(folderPath);
    emit firmwareFolderLoaded(folderPath);
}

void FlasherWidget::setScatterFile(const QString& filePath)
{
    m_scatterFile = filePath;
    m_scatterFileEdit->setText(filePath);
}

void FlasherWidget::setFirmwareFolder(const QString& folderPath)
{
    m_firmwareFolder = folderPath;
    m_firmwareFolderEdit->setText(folderPath);
}

void FlasherWidget::setFlashMode(int mode)
{
    m_flashMode = mode;
    m_flashModeCombo->setCurrentIndex(mode);
}

void FlasherWidget::setFlashSpeed(int speed)
{
    m_flashSpeed = speed;
    m_flashSpeedCombo->setCurrentIndex(speed);
}

void FlasherWidget::setVerifyAfterWrite(bool verify)
{
    m_verifyAfterWrite = verify;
    m_verifyAfterWriteCheck->setChecked(verify);
}

void FlasherWidget::setAutoReboot(bool autoReboot)
{
    m_autoReboot = autoReboot;
    m_autoRebootCheck->setChecked(autoReboot);
}

QString FlasherWidget::getScatterFile() const { return m_scatterFile; }
QString FlasherWidget::getFirmwareFolder() const { return m_firmwareFolder; }
int FlasherWidget::getFlashMode() const { return m_flashMode; }
int FlasherWidget::getFlashSpeed() const { return m_flashSpeed; }

void FlasherWidget::onScatterFileBrowse()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Select Scatter File", 
                                                     QDir::homePath(), "Scatter Files (*.txt *.scatter);;All Files (*.*)");
    if (!filePath.isEmpty()) {
        loadScatterFile(filePath);
    }
}

void FlasherWidget::onFirmwareFolderBrowse()
{
    QString folderPath = QFileDialog::getExistingDirectory(this, "Select Firmware Folder", 
                                                           QDir::homePath());
    if (!folderPath.isEmpty()) {
        loadFirmwareFolder(folderPath);
    }
}

void FlasherWidget::onStartFlashing()
{
    startFlashing();
}

void FlasherWidget::onStopFlashing()
{
    stopFlashing();
}

void FlasherWidget::onFlashModeChanged(int index)
{
    m_flashMode = index;
}

void FlasherWidget::onFlashSpeedChanged(int index)
{
    m_flashSpeed = index;
}

void FlasherWidget::onVerifyAfterWriteChanged(bool checked)
{
    m_verifyAfterWrite = checked;
}

void FlasherWidget::onAutoRebootChanged(bool checked)
{
    m_autoReboot = checked;
}

void FlasherWidget::onShowAdvancedOptions()
{
    if (!m_advancedOptions->isVisible()) {
        m_advancedOptions->show();
        m_advancedOptions->raise();
    }
}

void FlasherWidget::onShowScatterEditor()
{
    if (!m_scatterEditor->isVisible()) {
        m_scatterEditor->show();
        m_scatterEditor->raise();
    }
}

void FlasherWidget::onProgressUpdated(int percent)
{
    m_progressBar->setValue(percent);
    m_progressLabel->setText("Progress: " + QString::number(percent) + "%");
    emit flashProgress(percent);
}

void FlasherWidget::onStatusUpdated(const QString& status)
{
    m_statusLabel->setText("Status: " + status);
    m_logTextEdit->append(status);
    emit flashStatus(status);
}

void FlasherWidget::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasUrls()) {
        event->acceptProposedAction();
    }
}

void FlasherWidget::dropEvent(QDropEvent *event)
{
    foreach (const QUrl &url, event->mimeData()->urls()) {
        QString filePath = url.toLocalFile();
        if (filePath.endsWith(".txt", Qt::CaseInsensitive) || 
            filePath.endsWith(".scatter", Qt::CaseInsensitive)) {
            loadScatterFile(filePath);
            break;
        }
    }
    event->acceptProposedAction();
}
