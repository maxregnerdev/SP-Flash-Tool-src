#include "AppSettings.h"
#include "../Utils/Logger.h"
#include "../Utils/SystemInfo.h"
#include <QSettings>
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

AppSettings* AppSettings::s_instance = nullptr;

AppSettings::AppSettings(QObject *parent) :
    QObject(parent),
    m_settings(nullptr),
    m_initialized(false)
{
    // Initialize with default settings file path
    QString appName = "MaxRegnerFlashTool";
    QString orgName = "MaxRegnerDev";
    
    // Set settings file path
    m_settingsFilePath = QStandardPaths::writableLocation(QStandardPaths::ConfigLocation) + 
                         "/" + orgName + "/" + appName + "/settings.ini";
    
    // Create directory if it doesn't exist
    QDir dir(QFileInfo(m_settingsFilePath).path());
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    
    // Initialize QSettings
    m_settings = new QSettings(m_settingsFilePath, QSettings::IniFormat, this);
    m_settings->setIniCodec("UTF-8");
    
    LOG_INFO("AppSettings initialized with file: " + m_settingsFilePath);
}

AppSettings::~AppSettings()
{
    saveSettings();
    if (m_settings) {
        delete m_settings;
    }
    LOG_INFO("AppSettings destroyed");
}

void AppSettings::initialize()
{
    if (!s_instance) {
        s_instance = new AppSettings();
    }
}

AppSettings* AppSettings::instance()
{
    return s_instance;
}

void AppSettings::cleanup()
{
    if (s_instance) {
        delete s_instance;
        s_instance = nullptr;
    }
}

void AppSettings::setSetting(const QString& category, const QString& key, const QVariant& value)
{
    QMutexLocker locker(&m_mutex);
    
    // Store in cache
    m_settingsCache[category][key] = value;
    
    // Store in QSettings
    QString group = "Settings/" + category;
    m_settings->beginGroup(group);
    m_settings->setValue(key, value);
    m_settings->endGroup();
    
    // Emit signal
    emit settingChanged(category, key, value);
    
    LOG_DEBUG("Setting set: " + category + "/" + key + " = " + value.toString());
}

QVariant AppSettings::getSetting(const QString& category, const QString& key, const QVariant& defaultValue) const
{
    QMutexLocker locker(&m_mutex);
    
    // Check cache first
    if (m_settingsCache.contains(category) && m_settingsCache[category].contains(key)) {
        return m_settingsCache[category][key];
    }
    
    // Check QSettings
    QString group = "Settings/" + category;
    m_settings->beginGroup(group);
    QVariant value = m_settings->value(key, defaultValue);
    m_settings->endGroup();
    
    // Cache the value
    m_settingsCache[category][key] = value;
    
    return value;
}

bool AppSettings::hasSetting(const QString& category, const QString& key) const
{
    QMutexLocker locker(&m_mutex);
    
    // Check cache first
    if (m_settingsCache.contains(category) && m_settingsCache[category].contains(key)) {
        return true;
    }
    
    // Check QSettings
    QString group = "Settings/" + category;
    m_settings->beginGroup(group);
    bool exists = m_settings->contains(key);
    m_settings->endGroup();
    
    return exists;
}

void AppSettings::removeSetting(const QString& category, const QString& key)
{
    QMutexLocker locker(&m_mutex);
    
    // Remove from cache
    if (m_settingsCache.contains(category)) {
        m_settingsCache[category].remove(key);
    }
    
    // Remove from QSettings
    QString group = "Settings/" + category;
    m_settings->beginGroup(group);
    m_settings->remove(key);
    m_settings->endGroup();
    
    LOG_DEBUG("Setting removed: " + category + "/" + key);
}

void AppSettings::removeCategory(const QString& category)
{
    QMutexLocker locker(&m_mutex);
    
    // Remove from cache
    m_settingsCache.remove(category);
    
    // Remove from QSettings
    QString group = "Settings/" + category;
    m_settings->beginGroup(group);
    m_settings->remove("");
    m_settings->endGroup();
    
    LOG_DEBUG("Category removed: " + category);
}

void AppSettings::clearAllSettings()
{
    QMutexLocker locker(&m_mutex);
    
    // Clear cache
    m_settingsCache.clear();
    
    // Clear QSettings
    m_settings->clear();
    
    LOG_INFO("All settings cleared");
    emit settingsCleared();
}

void AppSettings::setValue(const QString& key, const QVariant& value, const QString& category)
{
    setSetting(category, key, value);
}

QVariant AppSettings::getValue(const QString& key, const QVariant& defaultValue, const QString& category) const
{
    return getSetting(category, key, defaultValue);
}

bool AppSettings::getBoolean(const QString& key, bool defaultValue, const QString& category) const
{
    return getValue(key, defaultValue, category).toBool();
}

int AppSettings::getInteger(const QString& key, int defaultValue, const QString& category) const
{
    return getValue(key, defaultValue, category).toInt();
}

QString AppSettings::getString(const QString& key, const QString& defaultValue, const QString& category) const
{
    return getValue(key, defaultValue, category).toString();
}

double AppSettings::getDouble(const QString& key, double defaultValue, const QString& category) const
{
    return getValue(key, defaultValue, category).toDouble();
}

void AppSettings::loadDefaultSettings()
{
    LOG_INFO("Loading default settings");
    
    // General settings
    setSetting("General", "Language", "en");
    setSetting("General", "CheckForUpdates", true);
    setSetting("General", "AutoConnect", false);
    setSetting("General", "ShowTrayIcon", true);
    setSetting("General", "MinimizeToTray", false);
    
    // Appearance settings
    setSetting("Appearance", "DarkTheme", true);
    setSetting("Appearance", "FontSize", 10);
    setSetting("Appearance", "Style", "Fusion");
    setSetting("Appearance", "WindowWidth", 1200);
    setSetting("Appearance", "WindowHeight", 800);
    setSetting("Appearance", "WindowMaximized", false);
    
    // Connection settings
    setSetting("Connection", "BaudRate", 921600);
    setSetting("Connection", "Timeout", 30);
    setSetting("Connection", "RetryCount", 3);
    setSetting("Connection", "ConnectionType", "USB");
    setSetting("Connection", "AutoReconnect", true);
    
    // Flash settings
    setSetting("Flash", "VerifyAfterWrite", true);
    setSetting("Flash", "AutoReboot", true);
    setSetting("Flash", "FlashMode", 0); // Download Only
    setSetting("Flash", "FlashSpeed", 2); // Normal
    setSetting("Flash", "FormatBeforeFlash", false);
    setSetting("Flash", "EraseBeforeFlash", false);
    
    // Advanced settings
    setSetting("Advanced", "EnableLogging", true);
    setSetting("Advanced", "LogLevel", "Info");
    setSetting("Advanced", "LogFile", "flashtool.log");
    setSetting("Advanced", "ShowDebugInfo", false);
    
    // Logging settings
    setSetting("Logging", "LogToFile", true);
    setSetting("Logging", "LogToConsole", true);
    setSetting("Logging", "MaxLogSize", 10240); // 10MB
    setSetting("Logging", "MaxLogFiles", 5);
    
    // Backup settings
    setSetting("Backup", "BackupPath", QDir::homePath() + "/FlashToolBackups");
    setSetting("Backup", "AutoBackup", false);
    setSetting("Backup", "BackupBeforeFlash", false);
    setSetting("Backup", "CompressionEnabled", true);
    
    // Update settings
    setSetting("Update", "CheckInterval", 7); // Days
    setSetting("Update", "AutoDownload", false);
    setSetting("Update", "BetaUpdates", false);
    
    // Language settings
    setSetting("Language", "Current", "en");
    setSetting("Language", "Fallback", "en");
    
    LOG_INFO("Default settings loaded");
}

void AppSettings::saveSettings()
{
    QMutexLocker locker(&m_mutex);
    
    // Sync cache to QSettings
    for (auto categoryIt = m_settingsCache.constBegin(); categoryIt != m_settingsCache.constEnd(); ++categoryIt) {
        QString category = categoryIt.key();
        QString group = "Settings/" + category;
        
        m_settings->beginGroup(group);
        for (auto keyIt = categoryIt->constBegin(); keyIt != categoryIt->constEnd(); ++keyIt) {
            QString key = keyIt.key();
            QVariant value = keyIt.value();
            m_settings->setValue(key, value);
        }
        m_settings->endGroup();
    }
    
    m_settings->sync();
    
    LOG_INFO("Settings saved");
    emit settingsSaved();
}

void AppSettings::loadSettings()
{
    QMutexLocker locker(&m_mutex);
    
    // Clear cache
    m_settingsCache.clear();
    
    // Load all settings from QSettings
    m_settings->beginGroup("Settings");
    QStringList categories = m_settings->childGroups();
    m_settings->endGroup();
    
    foreach (const QString& category, categories) {
        QString group = "Settings/" + category;
        m_settings->beginGroup(group);
        QStringList keys = m_settings->childKeys();
        
        foreach (const QString& key, keys) {
            QVariant value = m_settings->value(key);
            m_settingsCache[category][key] = value;
        }
        
        m_settings->endGroup();
    }
    
    LOG_INFO("Settings loaded: " + QString::number(m_settingsCache.size()) + " categories");
    emit settingsLoaded();
}

QString AppSettings::getSettingsFilePath() const
{
    return m_settingsFilePath;
}

void AppSettings::setSettingsFilePath(const QString& path)
{
    QMutexLocker locker(&m_mutex);
    
    // Save current settings before changing path
    saveSettings();
    
    // Close current QSettings
    if (m_settings) {
        m_settings->sync();
        delete m_settings;
    }
    
    // Set new path
    m_settingsFilePath = path;
    
    // Create directory if it doesn't exist
    QDir dir(QFileInfo(path).path());
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    
    // Create new QSettings
    m_settings = new QSettings(path, QSettings::IniFormat, this);
    m_settings->setIniCodec("UTF-8");
    
    // Reload settings
    m_settingsCache.clear();
    loadSettings();
    
    LOG_INFO("Settings file path changed to: " + path);
}

bool AppSettings::exportSettings(const QString& filePath)
{
    QMutexLocker locker(&m_mutex);
    
    // Create JSON document
    QJsonObject settingsObject;
    
    for (auto categoryIt = m_settingsCache.constBegin(); categoryIt != m_settingsCache.constEnd(); ++categoryIt) {
        QString category = categoryIt.key();
        QJsonObject categoryObject;
        
        for (auto keyIt = categoryIt->constBegin(); keyIt != categoryIt->constEnd(); ++keyIt) {
            QString key = keyIt.key();
            QVariant value = keyIt.value();
            
            // Convert QVariant to QJsonValue
            if (value.type() == QVariant::String) {
                categoryObject[key] = value.toString();
            } else if (value.type() == QVariant::Int) {
                categoryObject[key] = value.toInt();
            } else if (value.type() == QVariant::Double) {
                categoryObject[key] = value.toDouble();
            } else if (value.type() == QVariant::Bool) {
                categoryObject[key] = value.toBool();
            } else {
                categoryObject[key] = value.toString();
            }
        }
        
        settingsObject[category] = categoryObject;
    }
    
    // Write to file
    QJsonDocument document(settingsObject);
    QFile file(filePath);
    
    if (!file.open(QIODevice::WriteOnly)) {
        LOG_ERROR("Failed to export settings: " + file.errorString());
        return false;
    }
    
    file.write(document.toJson());
    file.close();
    
    LOG_INFO("Settings exported to: " + filePath);
    return true;
}

bool AppSettings::importSettings(const QString& filePath)
{
    QMutexLocker locker(&m_mutex);
    
    QFile file(filePath);
    
    if (!file.open(QIODevice::ReadOnly)) {
        LOG_ERROR("Failed to import settings: " + file.errorString());
        return false;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonDocument document = QJsonDocument::fromJson(data);
    if (document.isNull()) {
        LOG_ERROR("Invalid JSON format in settings file");
        return false;
    }
    
    QJsonObject settingsObject = document.object();
    
    // Clear current settings
    clearAllSettings();
    
    // Import settings
    for (auto it = settingsObject.constBegin(); it != settingsObject.constEnd(); ++it) {
        QString category = it.key();
        QJsonObject categoryObject = it.value().toObject();
        
        for (auto categoryIt = categoryObject.constBegin(); categoryIt != categoryObject.constEnd(); ++categoryIt) {
            QString key = categoryIt.key();
            QJsonValue value = categoryIt.value();
            
            if (value.isString()) {
                setSetting(category, key, value.toString());
            } else if (value.isDouble()) {
                setSetting(category, key, value.toDouble());
            } else if (value.isBool()) {
                setSetting(category, key, value.toBool());
            } else if (value.isNull()) {
                setSetting(category, key, QString());
            }
        }
    }
    
    LOG_INFO("Settings imported from: " + filePath);
    return true;
}

void AppSettings::notifySettingChanged(const QString& category, const QString& key)
{
    QMutexLocker locker(&m_mutex);
    
    if (m_settingsCache.contains(category) && m_settingsCache[category].contains(key)) {
        QVariant value = m_settingsCache[category][key];
        emit settingChanged(category, key, value);
    }
}

void AppSettings::onSettingChanged(const QString& category, const QString& key, const QVariant& value)
{
    LOG_DEBUG("Setting changed: " + category + "/" + key + " = " + value.toString());
}

QString AppSettings::getCategoryKey(const QString& category, const QString& key) const
{
    return category + "/" + key;
}

void AppSettings::ensureCategoryExists(const QString& category)
{
    if (!m_settingsCache.contains(category)) {
        m_settingsCache[category] = QMap<QString, QVariant>();
    }
}
