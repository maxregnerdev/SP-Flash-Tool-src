#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>
#include <QFile>
#include <QTextStream>
#include <QMutex>
#include <QMutexLocker>
#include <QDateTime>
#include <QDebug>
#include <memory>

class Logger : public QObject
{
    Q_OBJECT

public:
    explicit Logger(QObject *parent = nullptr);
    ~Logger() override;

    // Initialization
    static void initialize(const QString& appName);
    static Logger* instance();
    static void cleanup();

    // Logging levels
    enum LogLevel {
        Debug,
        Info,
        Warning,
        Error,
        Critical,
        Fatal
    };

    // Logging methods
    static void log(LogLevel level, const QString& message, const QString& context = QString());
    static void debug(const QString& message, const QString& context = QString());
    static void info(const QString& message, const QString& context = QString());
    static void warning(const QString& message, const QString& context = QString());
    static void error(const QString& message, const QString& context = QString());
    static void critical(const QString& message, const QString& context = QString());
    static void fatal(const QString& message, const QString& context = QString());

    // Log to file
    void setLogFile(const QString& filePath);
    QString getLogFile() const;
    bool isLoggingToFile() const;

    // Log to console
    void setLogToConsole(bool enable);
    bool isLoggingToConsole() const;

    // Log level
    void setLogLevel(LogLevel level);
    LogLevel getLogLevel() const;
    QString getLogLevelString(LogLevel level) const;

    // Maximum log size
    void setMaxLogSize(int size);
    int getMaxLogSize() const;

    // Log rotation
    void setMaxLogFiles(int count);
    int getMaxLogFiles() const;
    void rotateLogs();

    // Log entry
    struct LogEntry {
        QString timestamp;
        LogLevel level;
        QString message;
        QString context;
    };

    // Get log entries
    QList<LogEntry> getLogEntries() const;
    void clearLogEntries();

    // Export log
    bool exportLog(const QString& filePath);

signals:
    void logMessage(LogLevel level, const QString& message, const QString& context);
    void logEntryAdded(const LogEntry& entry);

public slots:
    void onLogMessage(LogLevel level, const QString& message, const QString& context);

private:
    // Internal methods
    void writeToFile(const QString& message);
    void writeToConsole(const QString& message);
    QString formatMessage(LogLevel level, const QString& message, const QString& context);
    QString getTimestamp() const;
    QString getLevelString(LogLevel level) const;
    void ensureLogFileOpen();
    void checkLogRotation();

    // State
    QString m_appName;
    QString m_logFilePath;
    QFile m_logFile;
    QTextStream m_logStream;
    LogLevel m_logLevel;
    bool m_logToConsole;
    int m_maxLogSize;
    int m_maxLogFiles;
    QList<LogEntry> m_logEntries;
    mutable QMutex m_mutex;

    // Static instance
    static Logger* s_instance;
};

// Macro definitions for easy logging
#define LOG_DEBUG(message) Logger::debug(message, QString(__FILE__) + ":" + QString(__func__) + ":" + QString::number(__LINE__))
#define LOG_INFO(message) Logger::info(message, QString(__FILE__) + ":" + QString(__func__) + ":" + QString::number(__LINE__))
#define LOG_WARNING(message) Logger::warning(message, QString(__FILE__) + ":" + QString(__func__) + ":" + QString::number(__LINE__))
#define LOG_ERROR(message) Logger::error(message, QString(__FILE__) + ":" + QString(__func__) + ":" + QString::number(__LINE__))
#define LOG_CRITICAL(message) Logger::critical(message, QString(__FILE__) + ":" + QString(__func__) + ":" + QString::number(__LINE__))
#define LOG_FATAL(message) Logger::fatal(message, QString(__FILE__) + ":" + QString(__func__) + ":" + QString::number(__LINE__))

#endif // LOGGER_H
