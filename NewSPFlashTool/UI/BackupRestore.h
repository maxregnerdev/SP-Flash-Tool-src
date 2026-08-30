#ifndef BACKUPRESTORE_H
#define BACKUPRESTORE_H

#include <QWidget>
#include <QScopedPointer>
#include <QTabWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QGroupBox>
#include <QLabel>
#include <QProgressBar>
#include <QTextEdit>
#include <QTreeWidget>
#include <QToolButton>
#include <QDateTime>

class BackupManager;
class RestoreManager;

class BackupRestore : public QWidget
{
    Q_OBJECT

public:
    explicit BackupRestore(QWidget *parent = nullptr);
    ~BackupRestore() override;

    // UI Setup
    void setupUI();
    void setupConnections();
    void setupStyles();

    // Backup operations
    bool startBackup(const QStringList& partitions);
    bool stopBackup();
    bool isBackingUp() const;
    
    // Restore operations
    bool startRestore(const QString& backupFile);
    bool stopRestore();
    bool isRestoring() const;

    // Backup management
    QStringList getBackupList() const;
    bool deleteBackup(const QString& backupName);
    QString getBackupInfo(const QString& backupName) const;

    // Settings
    void setBackupPath(const QString& path);
    void setCompressionEnabled(bool enabled);
    void setAutoBackup(bool enabled);
    void setBackupBeforeFlash(bool enabled);

    // Information
    QString getBackupPath() const;
    bool isCompressionEnabled() const;
    bool isAutoBackupEnabled() const;
    bool isBackupBeforeFlashEnabled() const;

signals:
    void backupStarted();
    void backupCompleted(bool success, const QString& message);
    void backupProgress(int percent);
    void backupStatus(const QString& status);
    void restoreStarted();
    void restoreCompleted(bool success, const QString& message);
    void restoreProgress(int percent);
    void restoreStatus(const QString& status);
    void backupListUpdated();
    void errorOccurred(const QString& error);

public slots:
    void onBackupPathBrowse();
    void onBackupPathChanged(const QString& text);
    void onStartBackup();
    void onStopBackup();
    void onStartRestore();
    void onStopRestore();
    void onCompressionChanged(bool checked);
    void onAutoBackupChanged(bool checked);
    void onBackupBeforeFlashChanged(bool checked);
    void onBackupSelectionChanged();
    void onDeleteBackup();
    void onRefreshBackupList();
    void onBackupProgressUpdated(int percent);
    void onBackupStatusUpdated(const QString& status);
    void onRestoreProgressUpdated(int percent);
    void onRestoreStatusUpdated(const QString& status);

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;

private:
    // UI Components
    QTabWidget *m_tabWidget;
    QWidget *m_backupTab;
    QWidget *m_restoreTab;
    QWidget *m_manageTab;

    // Backup Tab
    QGroupBox *m_backupOptionsGroup;
    QGroupBox *m_partitionSelectionGroup;
    QGroupBox *m_progressGroup;

    QLineEdit *m_backupPathEdit;
    QToolButton *m_backupPathBrowseButton;
    QCheckBox *m_compressionCheck;
    QCheckBox *m_autoBackupCheck;
    QCheckBox *m_backupBeforeFlashCheck;
    QTreeWidget *m_partitionTree;
    QPushButton *m_selectAllButton;
    QPushButton *m_deselectAllButton;
    QPushButton *m_startBackupButton;
    QPushButton *m_stopBackupButton;
    QProgressBar *m_backupProgressBar;
    QLabel *m_backupProgressLabel;
    QLabel *m_backupStatusLabel;
    QTextEdit *m_backupLogTextEdit;

    // Restore Tab
    QGroupBox *m_restoreOptionsGroup;
    QGroupBox *m_restoreProgressGroup;

    QComboBox *m_backupSelectionCombo;
    QPushButton *m_refreshBackupListButton;
    QTextEdit *m_backupInfoTextEdit;
    QPushButton *m_startRestoreButton;
    QPushButton *m_stopRestoreButton;
    QProgressBar *m_restoreProgressBar;
    QLabel *m_restoreProgressLabel;
    QLabel *m_restoreStatusLabel;
    QTextEdit *m_restoreLogTextEdit;

    // Manage Tab
    QGroupBox *m_manageOptionsGroup;
    QTreeWidget *m_backupListTree;
    QPushButton *m_deleteBackupButton;
    QPushButton *m_viewBackupInfoButton;
    QTextEdit *m_backupDetailsTextEdit;

    // State
    bool m_backingUp;
    bool m_restoring;
    QString m_backupPath;
    bool m_compressionEnabled;
    bool m_autoBackupEnabled;
    bool m_backupBeforeFlashEnabled;
    
    // Components
    QScopedPointer<BackupManager> m_backupManager;
    QScopedPointer<RestoreManager> m_restoreManager;
};

#endif // BACKUPRESTORE_H
