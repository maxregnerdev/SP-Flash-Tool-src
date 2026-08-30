#ifndef APPSETTINGS_H
#define APPSETTINGS_H

#include <QObject>
#include <QSettings>
#include <QMap>
#include <QVariant>
#include <QMutex>
#include <QMutexLocker>

class AppSettings : public QObject
{
    Q_OBJECT

public:
    explicit AppSettings(QObject *parent = nullptr);
    ~AppSettings() override;

    // Initialization
    static void initialize();
    static AppSettings* instance();
    static void cleanup();

    // Settings management
    void setSetting(const QString& category, const QString& key, const QVariant& value);
    QVariant getSetting(const QString& category, const QString& key, const QVariant& defaultValue = QVariant()) const;
    bool hasSetting(const QString& category, const QString& key) const;
    void removeSetting(const QString& category, const QString& key);
    void removeCategory(const QString& category);
    void clearAllSettings();

    // Convenience methods
    void setValue(const QString& key, const QVariant& value, const QString& category = "General");
    QVariant getValue(const QString& key, const QVariant& defaultValue = QVariant(), const QString& category = "General") const;
    bool getBoolean(const QString& key, bool defaultValue = false, const QString& category = "General") const;
    int getInteger(const QString& key, int defaultValue = 0, const QString& category = "General") const;
    QString getString(const QString& key, const QString& defaultValue = QString(), const QString& category = "General") const;
    double getDouble(const QString& key, double defaultValue = 0.0, const QString& category = "General") const;

    // Settings categories
    enum SettingsCategory {
        General,
        Appearance,
        Connection,
        Flash,
        Advanced,
        Logging,
        Backup,
        Update,
        Language,
        Shortcuts,
        Custom
    };

    // Default settings
    void loadDefaultSettings();
    void saveSettings();
    void loadSettings();

    // Settings file
    QString getSettingsFilePath() const;
    void setSettingsFilePath(const QString& path);

    // Export/Import
    bool exportSettings(const QString& filePath);
    bool importSettings(const QString& filePath);

    // Change notification
    void notifySettingChanged(const QString& category, const QString& key);

signals:
    void settingChanged(const QString& category, const QString& key, const QVariant& value);
    void settingsLoaded();
    void settingsSaved();
    void settingsCleared();

public slots:
    void onSettingChanged(const QString& category, const QString& key, const QVariant& value);

private:
    // Internal methods
    QString getCategoryKey(const QString& category, const QString& key) const;
    void ensureCategoryExists(const QString& category);

    // Settings storage
    QSettings *m_settings;
    QMap<QString, QMap<QString, QVariant>> m_settingsCache;
    mutable QMutex m_mutex;

    // State
    QString m_settingsFilePath;
    bool m_initialized;

    // Static instance
    static AppSettings* s_instance;
};

#endif // APPSETTINGS_H
