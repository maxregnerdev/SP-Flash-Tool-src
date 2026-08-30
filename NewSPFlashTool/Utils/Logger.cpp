#include "Logger.h"
#include "../Settings/AppSettings.h"
#include <QDir>
#include <QFileInfo>
#include <QStandardPaths>
#include <QTextCodec>

Logger* Logger::s_instance = nullptr;

Logger::Logger(QObject *parent) :
    QObject(parent),
    m_appName("MaxRegnerFlashTool"),
    m_logToConsole(true),
    m_logLevel(Info),
    m_maxLogSize(10 * 1024 * 1024), // 10MB
    m_maxLogFiles(5)
{
    // Initialize log file path
    QString logDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(logDir);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    
    m_logFilePath = logDir + "/" + m_appName + ".log";
    
    // Open log file
    ensureLogFileOpen();
    
    LOG_INFO("Logger initialized");
}

Logger::~Logger()
{
    if (m_logFile.isOpen()) {
        m_logFile.close();
    }
    LOG_INFO("Logger destroyed");
}

void Logger::initialize(const QString& appName)
{
    if (!s_instance) {
        s_instance = new Logger();
        s_instance->m_appName = appName;
    }
}

Logger* Logger::instance()
{
    return s_instance;
}

void Logger::cleanup()
{
    if (s_instance) {
        delete s_instance;
        s_instance = nullptr;
    }
}

void Logger::log(LogLevel level, const QString& message, const QString& context)
{
    if (!s_instance) {
        initialize("MaxRegnerFlashTool");
    }
    
    s_instance->onLogMessage(level, message, context);
}

void Logger::debug(const QString& message, const QString& context)
{
    log(Debug, message, context);
}

void Logger::info(const QString& message, const QString& context)
{
    log(Info, message, context);
}

void Logger::warning(const QString& message, const QString& context)
{
    log(Warning, message, context);
}

void Logger::error(const QString& message, const QString& context)
{
    log(Error, message, context);
}

void Logger::critical(const QString& message, const QString& context)
{
    log(Critical, message, context);
}

void Logger::fatal(const QString& message, const QString& context)
{
    log(Fatal, message, context);
}

void Logger::setLogFile(const QString& filePath)
{
    QMutexLocker locker(&m_mutex);
    
    if (m_logFile.isOpen()) {
        m_logFile.close();
    }
    
    m_logFilePath = filePath;
    ensureLogFileOpen();
}

QString Logger::getLogFile() const
{
    QMutexLocker locker(&m_mutex);
    return m_logFilePath;
}

bool Logger::isLoggingToFile() const
{
    QMutexLocker locker(&m_mutex);
    return m_logFile.isOpen();
}

void Logger::setLogToConsole(bool enable)
{
    QMutexLocker locker(&m_mutex);
    m_logToConsole = enable;
}

bool Logger::isLoggingToConsole() const
{
    QMutexLocker locker(&m_mutex);
    return m_logToConsole;
}

void Logger::setLogLevel(LogLevel level)
{
    QMutexLocker locker(&m_mutex);
    m_logLevel = level;
}

Logger::LogLevel Logger::getLogLevel() const
{
    QMutexLocker locker(&m_mutex);
    return m_logLevel;
}

QString Logger::getLogLevelString(LogLevel level) const
{
    switch (level) {
    case Debug: return "DEBUG";
    case Info: return "INFO";
    case Warning: return "WARNING";
    case Error: return "ERROR";
    case Critical: return "CRITICAL";
    case Fatal: return "FATAL";
    default: return "UNKNOWN";
    }
}

void Logger::setMaxLogSize(int size)
{
    QMutexLocker locker(&m_mutex);
    m_maxLogSize = size;
}

int Logger::getMaxLogSize() const
{
    QMutexLocker locker(&m_mutex);
    return m_maxLogSize;
}

void Logger::setMaxLogFiles(int count)
{
    QMutexLocker locker(&m_mutex);
    m_maxLogFiles = count;
}

int Logger::getMaxLogFiles() const
{
    QMutexLocker locker(&m_mutex);
    return m_maxLogFiles;
}

void Logger::rotateLogs()
{
    QMutexLocker locker(&m_mutex);
    
    if (m_logFile.isOpen()) {
        m_logFile.close();
    }
    
    QFileInfo fileInfo(m_logFilePath);
    QString baseName = fileInfo.baseName();
    QString suffix = fileInfo.suffix();
    QString path = fileInfo.path();
    
    // Delete oldest log files
    for (int i = m_maxLogFiles - 1; i >= 1; --i) {
        QString oldLogPath = path + "/" + baseName + "." + QString::number(i) + "." + suffix;
        QString newLogPath = path + "/" + baseName + "." + QString::number(i + 1) + "." + suffix;
        
        QFile::remove(newLogPath);
        QFile::rename(oldLogPath, newLogPath);
    }
    
    // Rename current log to .1
    QString firstLogPath = path + "/" + baseName + ".1." + suffix;
    QFile::remove(firstLogPath);
    QFile::rename(m_logFilePath, firstLogPath);
    
    // Open new log file
    ensureLogFileOpen();
}

QList<Logger::LogEntry> Logger::getLogEntries() const
{
    QMutexLocker locker(&m_mutex);
    return m_logEntries;
}

void Logger::clearLogEntries()
{
    QMutexLocker locker(&m_mutex);
    m_logEntries.clear();
}

bool Logger::exportLog(const QString& filePath)
{
    QMutexLocker locker(&m_mutex);
    
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    
    QTextStream stream(&file);
    stream.setCodec(QTextCodec::codecForName("UTF-8"));
    
    for (const LogEntry& entry : m_logEntries) {
        stream << formatMessage(entry.level, entry.message, entry.context) << "\n";
    }
    
    file.close();
    return true;
}

void Logger::onLogMessage(LogLevel level, const QString& message, const QString& context)
{
    QMutexLocker locker(&m_mutex);
    
    // Check if we should log this level
    if (level < m_logLevel) {
        return;
    }
    
    // Create log entry
    LogEntry entry;
    entry.timestamp = getTimestamp();
    entry.level = level;
    entry.message = message;
    entry.context = context;
    
    // Format message
    QString formattedMessage = formatMessage(level, message, context);
    
    // Write to file
    if (m_logFile.isOpen()) {
        writeToFile(formattedMessage);
    }
    
    // Write to console
    if (m_logToConsole) {
        writeToConsole(formattedMessage);
    }
    
    // Add to entries list
    m_logEntries.append(entry);
    
    // Check log rotation
    checkLogRotation();
    
    // Emit signals
    emit logMessage(level, message, context);
    emit logEntryAdded(entry);
}

void Logger::writeToFile(const QString& message)
{
    if (m_logFile.isOpen()) {
        m_logStream << message << "\n";
        m_logStream.flush();
        m_logFile.flush();
    }
}

void Logger::writeToConsole(const QString& message)
{
    // Use qDebug, qInfo, etc. based on log level
    // For simplicity, we'll use qDebug for all levels
    qDebug() << message.toUtf8().constData();
}

QString Logger::formatMessage(LogLevel level, const QString& message, const QString& context)
{
    QString levelStr = getLevelString(level);
    QString timestamp = getTimestamp();
    
    if (context.isEmpty()) {
        return QString("[%1] [%2] %3").arg(timestamp).arg(levelStr).arg(message);
    } else {
        return QString("[%1] [%2] [%3] %4").arg(timestamp).arg(levelStr).arg(context).arg(message);
    }
}

QString Logger::getTimestamp() const
{
    return QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
}

QString Logger::getLevelString(LogLevel level) const
{
    return getLogLevelString(level);
}

void Logger::ensureLogFileOpen()
{
    if (!m_logFile.isOpen()) {
        m_logFile.setFileName(m_logFilePath);
        if (m_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
            m_logStream.setDevice(&m_logFile);
            m_logStream.setCodec(QTextCodec::codecForName("UTF-8"));
        } else {
            // Try to create directory
            QDir dir(QFileInfo(m_logFilePath).path());
            if (!dir.exists()) {
                dir.mkpath(".");
            }
            // Try again
            if (m_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
                m_logStream.setDevice(&m_logFile);
                m_logStream.setCodec(QTextCodec::codecForName("UTF-8"));
            }
        }
    }
}

void Logger::checkLogRotation()
{
    if (m_logFile.isOpen() && m_logFile.size() > m_maxLogSize) {
        rotateLogs();
    }
}
