#ifndef FLASHERWIDGET_H
#define FLASHERWIDGET_H

#include <QWidget>
#include <QScopedPointer>
#include <QTabWidget>
#include <QStackedWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QGroupBox>
#include <QLabel>
#include <QProgressBar>
#include <QTextEdit>
#include <QToolButton>

class ScatterFileEditor;
class AdvancedOptions;
class ProgressIndicator;

class FlasherWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FlasherWidget(QWidget *parent = nullptr);
    ~FlasherWidget() override;

    // UI Setup
    void setupUI();
    void setupConnections();
    void setupStyles();

    // Flash operations
    bool startFlashing();
    bool stopFlashing();
    bool isFlashing() const;
    void loadScatterFile(const QString& filePath);
    void loadFirmwareFolder(const QString& folderPath);

    // Settings
    void setScatterFile(const QString& filePath);
    void setFirmwareFolder(const QString& folderPath);
    void setFlashMode(int mode);
    void setFlashSpeed(int speed);
    void setVerifyAfterWrite(bool verify);
    void setAutoReboot(bool autoReboot);

    // Information
    QString getScatterFile() const;
    QString getFirmwareFolder() const;
    int getFlashMode() const;
    int getFlashSpeed() const;

signals:
    void flashStarted();
    void flashCompleted(bool success);
    void flashProgress(int percent);
    void flashStatus(const QString& status);
    void errorOccurred(const QString& error);
    void scatterFileLoaded(const QString& filePath);
    void firmwareFolderLoaded(const QString& folderPath);

public slots:
    void onScatterFileBrowse();
    void onFirmwareFolderBrowse();
    void onStartFlashing();
    void onStopFlashing();
    void onFlashModeChanged(int index);
    void onFlashSpeedChanged(int index);
    void onVerifyAfterWriteChanged(bool checked);
    void onAutoRebootChanged(bool checked);
    void onShowAdvancedOptions();
    void onShowScatterEditor();
    void onProgressUpdated(int percent);
    void onStatusUpdated(const QString& status);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;

private:
    // UI Components
    QTabWidget *m_tabWidget;
    QWidget *m_downloadTab;
    QWidget *m_formatTab;
    QWidget *m_readbackTab;
    QWidget *m_memoryTab;
    QWidget *m_advancedTab;

    // Download Tab
    QGroupBox *m_scatterGroup;
    QGroupBox *m_firmwareGroup;
    QGroupBox *m_flashOptionsGroup;
    QGroupBox *m_progressGroup;

    QLineEdit *m_scatterFileEdit;
    QLineEdit *m_firmwareFolderEdit;
    QToolButton *m_scatterBrowseButton;
    QToolButton *m_firmwareBrowseButton;

    QComboBox *m_flashModeCombo;
    QComboBox *m_flashSpeedCombo;
    QCheckBox *m_verifyAfterWriteCheck;
    QCheckBox *m_autoRebootCheck;
    QCheckBox *m_formatBeforeFlashCheck;
    QCheckBox *m_eraseBeforeFlashCheck;

    QPushButton *m_startButton;
    QPushButton *m_stopButton;
    QPushButton *m_advancedOptionsButton;
    QPushButton *m_scatterEditorButton;

    QProgressBar *m_progressBar;
    QLabel *m_progressLabel;
    QLabel *m_statusLabel;
    QTextEdit *m_logTextEdit;

    // Format Tab
    QGroupBox *m_formatOptionsGroup;
    QComboBox *m_formatTypeCombo;
    QCheckBox *m_formatAutoCheck;
    QCheckBox *m_formatManualCheck;
    QLineEdit *m_formatAddressEdit;
    QLineEdit *m_formatSizeEdit;
    QPushButton *m_formatStartButton;

    // Readback Tab
    QGroupBox *m_readbackOptionsGroup;
    QComboBox *m_readbackTypeCombo;
    QLineEdit *m_readbackAddressEdit;
    QLineEdit *m_readbackSizeEdit;
    QLineEdit *m_readbackFileEdit;
    QToolButton *m_readbackFileBrowseButton;
    QPushButton *m_readbackStartButton;

    // Memory Tab
    QGroupBox *m_memoryOptionsGroup;
    QComboBox *m_memoryOperationCombo;
    QLineEdit *m_memoryAddressEdit;
    QLineEdit *m_memorySizeEdit;
    QLineEdit *m_memoryFileEdit;
    QToolButton *m_memoryFileBrowseButton;
    QPushButton *m_memoryStartButton;

    // State
    bool m_flashing;
    bool m_connected;
    QString m_scatterFile;
    QString m_firmwareFolder;
    int m_flashMode;
    int m_flashSpeed;
    bool m_verifyAfterWrite;
    bool m_autoReboot;
    
    // Components
    QScopedPointer<ScatterFileEditor> m_scatterEditor;
    QScopedPointer<AdvancedOptions> m_advancedOptions;
    QScopedPointer<ProgressIndicator> m_progressIndicator;
};

#endif // FLASHERWIDGET_H
