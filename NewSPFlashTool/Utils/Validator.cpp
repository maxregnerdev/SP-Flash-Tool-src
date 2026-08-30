#include "Validator.h"
#include "Logger.h"
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QFileInfo>
#include <QCryptographicHash>
#include <QRegExp>
#include <QDebug>

Validator::Validator(QObject *parent) :
    QObject(parent),
    m_validationMode(Normal),
    m_lastErrorCode(0)
{
    LOG_INFO("Validator initialized");
}

Validator::~Validator()
{
    LOG_INFO("Validator destroyed");
}

bool Validator::validateScatterFile(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Validating scatter file: " + filePath);
    
    // Check if file exists
    if (!validateFileExists(filePath, errorMessage)) {
        m_lastError = errorMessage;
        m_lastErrorCode = -1;
        return false;
    }
    
    // Check file extension
    QStringList validExtensions = {".txt", ".scatter"};
    if (!validateFileExtension(filePath, validExtensions, errorMessage)) {
        m_lastError = errorMessage;
        m_lastErrorCode = -2;
        return false;
    }
    
    // Check file size (scatter files are usually small)
    if (!validateFileSize(filePath, 1024 * 1024, errorMessage)) { // 1MB max
        m_lastError = errorMessage;
        m_lastErrorCode = -3;
        return false;
    }
    
    // Validate content
    if (!validateScatterFileContent(filePath, errorMessage)) {
        m_lastError = errorMessage;
        m_lastErrorCode = -4;
        return false;
    }
    
    // Validate structure
    if (!validateScatterFileStructure(filePath, errorMessage)) {
        m_lastError = errorMessage;
        m_lastErrorCode = -5;
        return false;
    }
    
    LOG_INFO("Scatter file validated successfully: " + filePath);
    return true;
}

bool Validator::validateFirmwareFile(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Validating firmware file: " + filePath);
    
    // Check if file exists
    if (!validateFileExists(filePath, errorMessage)) {
        m_lastError = errorMessage;
        m_lastErrorCode = -1;
        return false;
    }
    
    // Check file size (firmware files are usually large)
    if (!validateFileSize(filePath, 1024 * 1024 * 1024, errorMessage)) { // 1GB max
        m_lastError = errorMessage;
        m_lastErrorCode = -2;
        return false;
    }
    
    // Validate binary content
    if (!validateBinaryFile(filePath, errorMessage)) {
        m_lastError = errorMessage;
        m_lastErrorCode = -3;
        return false;
    }
    
    LOG_INFO("Firmware file validated successfully: " + filePath);
    return true;
}

bool Validator::validateBackupFile(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Validating backup file: " + filePath);
    
    // Check if file exists
    if (!validateFileExists(filePath, errorMessage)) {
        m_lastError = errorMessage;
        m_lastErrorCode = -1;
        return false;
    }
    
    // Check file extension
    QStringList validExtensions = {".zip", ".tar", ".tgz", ".bak"};
    if (!validateFileExtension(filePath, validExtensions, errorMessage)) {
        m_lastError = errorMessage;
        m_lastErrorCode = -2;
        return false;
    }
    
    LOG_INFO("Backup file validated successfully: " + filePath);
    return true;
}

bool Validator::validatePreloaderFile(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Validating preloader file: " + filePath);
    
    // Check if file exists
    if (!validateFileExists(filePath, errorMessage)) {
        m_lastError = errorMessage;
        m_lastErrorCode = -1;
        return false;
    }
    
    // Check file extension
    QStringList validExtensions = {".bin", ".img"};
    if (!validateFileExtension(filePath, validExtensions, errorMessage)) {
        m_lastError = errorMessage;
        m_lastErrorCode = -2;
        return false;
    }
    
    // Check file size (preloader files are usually small)
    if (!validateFileSize(filePath, 1024 * 1024, errorMessage)) { // 1MB max
        m_lastError = errorMessage;
        m_lastErrorCode = -3;
        return false;
    }
    
    // Validate binary content
    if (!validateBinaryFile(filePath, errorMessage)) {
        m_lastError = errorMessage;
        m_lastErrorCode = -4;
        return false;
    }
    
    LOG_INFO("Preloader file validated successfully: " + filePath);
    return true;
}

bool Validator::validateChecksumFile(const QString& filePath, const QString& checksum, QString& errorMessage)
{
    LOG_DEBUG("Validating checksum for file: " + filePath);
    
    // Calculate checksum
    QString calculatedChecksum = calculateMD5(filePath, errorMessage);
    if (calculatedChecksum.isEmpty()) {
        m_lastError = errorMessage;
        m_lastErrorCode = -1;
        return false;
    }
    
    // Compare checksums
    if (calculatedChecksum.toUpper() != checksum.toUpper()) {
        errorMessage = "Checksum mismatch: expected " + checksum + ", got " + calculatedChecksum;
        m_lastError = errorMessage;
        m_lastErrorCode = -2;
        return false;
    }
    
    LOG_INFO("Checksum validated successfully for file: " + filePath);
    return true;
}

bool Validator::validatePath(const QString& path, bool isDirectory, QString& errorMessage)
{
    if (isDirectory) {
        return validateDirectory(path, errorMessage);
    } else {
        return validateFile(path, errorMessage);
    }
}

bool Validator::validateDirectory(const QString& path, QString& errorMessage)
{
    LOG_DEBUG("Validating directory: " + path);
    
    QDir dir(path);
    if (!dir.exists()) {
        errorMessage = "Directory does not exist: " + path;
        return false;
    }
    
    if (!dir.isReadable()) {
        errorMessage = "Directory is not readable: " + path;
        return false;
    }
    
    LOG_INFO("Directory validated successfully: " + path);
    return true;
}

bool Validator::validateFile(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Validating file: " + filePath);
    
    QFileInfo fileInfo(filePath);
    if (!fileInfo.exists()) {
        errorMessage = "File does not exist: " + filePath;
        return false;
    }
    
    if (!fileInfo.isFile()) {
        errorMessage = "Path is not a file: " + filePath;
        return false;
    }
    
    if (!fileInfo.isReadable()) {
        errorMessage = "File is not readable: " + filePath;
        return false;
    }
    
    LOG_INFO("File validated successfully: " + filePath);
    return true;
}

bool Validator::validateFileExists(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Checking file exists: " + filePath);
    
    QFileInfo fileInfo(filePath);
    if (!fileInfo.exists()) {
        errorMessage = "File does not exist: " + filePath;
        return false;
    }
    
    return true;
}

bool Validator::validateFileSize(const QString& filePath, qint64 maxSize, QString& errorMessage)
{
    LOG_DEBUG("Validating file size: " + filePath);
    
    QFileInfo fileInfo(filePath);
    qint64 fileSize = fileInfo.size();
    
    if (fileSize <= 0) {
        errorMessage = "File is empty: " + filePath;
        return false;
    }
    
    if (fileSize > maxSize) {
        errorMessage = QString("File is too large: %1 bytes (max: %2 bytes)").arg(fileSize).arg(maxSize);
        return false;
    }
    
    return true;
}

bool Validator::validateHexString(const QString& hexString, QString& errorMessage)
{
    LOG_DEBUG("Validating hex string: " + hexString);
    
    // Check if string is empty
    if (hexString.isEmpty()) {
        errorMessage = "Hex string is empty";
        return false;
    }
    
    // Check if string contains only hex characters
    QRegExp hexRegex("^[0-9A-Fa-f]+$");
    if (!hexRegex.exactMatch(hexString)) {
        errorMessage = "Invalid hex string: " + hexString;
        return false;
    }
    
    // Check length (should be even for byte representation)
    if (hexString.length() % 2 != 0) {
        errorMessage = "Hex string has odd length: " + hexString;
        return false;
    }
    
    return true;
}

bool Validator::validateDecimalString(const QString& decString, qint64 minValue, qint64 maxValue, QString& errorMessage)
{
    LOG_DEBUG("Validating decimal string: " + decString);
    
    // Check if string is empty
    if (decString.isEmpty()) {
        errorMessage = "Decimal string is empty";
        return false;
    }
    
    // Check if string contains only digits
    QRegExp decRegex("^[0-9]+$");
    if (!decRegex.exactMatch(decString)) {
        errorMessage = "Invalid decimal string: " + decString;
        return false;
    }
    
    // Convert to number and check range
    bool ok;
    qint64 value = decString.toLongLong(&ok);
    
    if (!ok) {
        errorMessage = "Decimal string is too large: " + decString;
        return false;
    }
    
    if (value < minValue || value > maxValue) {
        errorMessage = QString("Value out of range: %1 (min: %2, max: %3)").arg(value).arg(minValue).arg(maxValue);
        return false;
    }
    
    return true;
}

bool Validator::validateAddress(const QString& address, QString& errorMessage)
{
    LOG_DEBUG("Validating address: " + address);
    
    // Address can be in hex (with or without 0x prefix) or decimal
    QString addr = address.trimmed().toUpper();
    
    if (addr.startsWith("0X")) {
        addr = addr.mid(2);
    }
    
    // Check if it's a valid hex string
    if (!validateHexString(addr, errorMessage)) {
        // Try as decimal
        if (!validateDecimalString(address, 0, 0xFFFFFFFFFFFFFFFF, errorMessage)) {
            return false;
        }
    }
    
    return true;
}

bool Validator::validateSize(const QString& size, QString& errorMessage)
{
    LOG_DEBUG("Validating size: " + size);
    
    // Size can be in hex (with or without 0x prefix) or decimal
    // Can also include suffixes like KB, MB, GB
    QString sizeStr = size.trimmed().toUpper();
    
    if (sizeStr.endsWith("KB")) {
        sizeStr = sizeStr.left(sizeStr.length() - 2);
        if (!validateDecimalString(sizeStr, 0, 0xFFFFFFFF, errorMessage)) {
            return false;
        }
    } else if (sizeStr.endsWith("MB")) {
        sizeStr = sizeStr.left(sizeStr.length() - 2);
        if (!validateDecimalString(sizeStr, 0, 0xFFFFF, errorMessage)) {
            return false;
        }
    } else if (sizeStr.endsWith("GB")) {
        sizeStr = sizeStr.left(sizeStr.length() - 2);
        if (!validateDecimalString(sizeStr, 0, 0xFFFF, errorMessage)) {
            return false;
        }
    } else if (sizeStr.startsWith("0X")) {
        sizeStr = sizeStr.mid(2);
        if (!validateHexString(sizeStr, errorMessage)) {
            return false;
        }
    } else {
        if (!validateDecimalString(sizeStr, 0, 0xFFFFFFFFFFFFFFFF, errorMessage)) {
            return false;
        }
    }
    
    return true;
}

bool Validator::validatePort(const QString& port, QString& errorMessage)
{
    LOG_DEBUG("Validating port: " + port);
    
    // Check if port is empty
    if (port.isEmpty()) {
        errorMessage = "Port is empty";
        return false;
    }
    
    // Check port format
    // Windows: COM1, COM2, ..., COM255
    // Linux/Mac: /dev/ttyS*, /dev/ttyUSB*, /dev/ttyACM*, etc.
    QRegExp portRegex("(COM[0-9]{1,3}|/dev/tty[SUSBACM0-9]*)", Qt::CaseInsensitive);
    if (!portRegex.exactMatch(port)) {
        errorMessage = "Invalid port format: " + port;
        return false;
    }
    
    return true;
}

bool Validator::validateBaudRate(int baudRate, QString& errorMessage)
{
    LOG_DEBUG("Validating baud rate: " + QString::number(baudRate));
    
    // List of standard baud rates
    const int standardRates[] = {
        110, 300, 600, 1200, 2400, 4800, 9600, 14400, 19200, 38400, 
        56000, 57600, 115200, 128000, 230400, 256000, 460800, 
        500000, 921600, 1000000, 2000000, 3000000, 4000000
    };
    
    // Check if baud rate is standard
    for (int rate : standardRates) {
        if (baudRate == rate) {
            return true;
        }
    }
    
    // If not standard, check if it's within valid range
    if (baudRate >= 110 && baudRate <= 4000000) {
        return true;
    }
    
    errorMessage = QString("Invalid baud rate: %1").arg(baudRate);
    return false;
}

bool Validator::validateScatterFileContent(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Validating scatter file content: " + filePath);
    
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        errorMessage = "Failed to open scatter file: " + file.errorString();
        return false;
    }
    
    QTextStream stream(&file);
    QString content = stream.readAll();
    file.close();
    
    // Check if content is empty
    if (content.isEmpty()) {
        errorMessage = "Scatter file is empty";
        return false;
    }
    
    // Check for common scatter file patterns
    // Mediatek scatter files typically have specific patterns
    QStringList requiredPatterns = {
        "preloader",
        "partition_index",
        "region",
        "storage",
        "partition_name",
        "file_name",
        "is_download",
        "type",
        "linear_start_addr",
        "physical_start_addr",
        "partition_size",
        "region_size",
        "storage",
        "boundary_check"
    };
    
    bool hasRequiredContent = false;
    for (const QString& pattern : requiredPatterns) {
        if (content.contains(pattern, Qt::CaseInsensitive)) {
            hasRequiredContent = true;
            break;
        }
    }
    
    if (!hasRequiredContent) {
        errorMessage = "Scatter file does not contain required patterns";
        return false;
    }
    
    return true;
}

bool Validator::validateFirmwareContent(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Validating firmware content: " + filePath);
    
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        errorMessage = "Failed to open firmware file: " + file.errorString();
        return false;
    }
    
    // Read first few bytes to check for binary content
    QByteArray header = file.read(16);
    file.close();
    
    // Check if file starts with common binary signatures
    // This is a simple check - in a real implementation, we would have more sophisticated checks
    for (int i = 0; i < header.size(); ++i) {
        if (header[i] == 0) {
            // Found null byte - likely binary
            return true;
        }
    }
    
    // If no null bytes found, it might be a text file
    // For firmware, we expect binary files
    errorMessage = "File appears to be text, not binary";
    return false;
}

bool Validator::validateBinaryFile(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Validating binary file: " + filePath);
    
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        errorMessage = "Failed to open file: " + file.errorString();
        return false;
    }
    
    // Read first few bytes to check for binary content
    QByteArray header = file.read(32);
    file.close();
    
    // Check for null bytes (common in binary files)
    for (int i = 0; i < header.size(); ++i) {
        if (header[i] == 0) {
            return true;
        }
    }
    
    // Check for non-printable characters
    for (int i = 0; i < header.size(); ++i) {
        if (header[i] < 32 && header[i] != 9 && header[i] != 10 && header[i] != 13) {
            return true;
        }
    }
    
    errorMessage = "File appears to be text, not binary";
    return false;
}

QString Validator::calculateFileChecksum(const QString& filePath, ChecksumType type, QString& errorMessage)
{
    LOG_DEBUG("Calculating checksum for file: " + filePath);
    
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        errorMessage = "Failed to open file: " + file.errorString();
        return QString();
    }
    
    QCryptographicHash hash(QCryptographicHash::Md5);
    
    switch (type) {
    case MD5:
        hash = QCryptographicHash(QCryptographicHash::Md5);
        break;
    case SHA1:
        hash = QCryptographicHash(QCryptographicHash::Sha1);
        break;
    case SHA256:
        hash = QCryptographicHash(QCryptographicHash::Sha256);
        break;
    case CRC32:
        // CRC32 is not directly supported by QCryptographicHash
        // We would need to implement it separately
        break;
    case Custom:
        // Custom checksum would be implemented as needed
        break;
    }
    
    // Read file in chunks to handle large files
    const int chunkSize = 4096;
    QByteArray chunk;
    
    while (!file.atEnd()) {
        chunk = file.read(chunkSize);
        hash.addData(chunk);
    }
    
    file.close();
    
    return QString(hash.result().toHex());
}

bool Validator::verifyFileChecksum(const QString& filePath, const QString& expectedChecksum, ChecksumType type, QString& errorMessage)
{
    LOG_DEBUG("Verifying checksum for file: " + filePath);
    
    QString calculatedChecksum = calculateFileChecksum(filePath, type, errorMessage);
    if (calculatedChecksum.isEmpty()) {
        return false;
    }
    
    if (calculatedChecksum.toUpper() != expectedChecksum.toUpper()) {
        errorMessage = QString("Checksum mismatch: expected %1, got %2").arg(expectedChecksum).arg(calculatedChecksum);
        return false;
    }
    
    return true;
}

QString Validator::calculateMD5(const QString& filePath, QString& errorMessage)
{
    return calculateFileChecksum(filePath, MD5, errorMessage);
}

QString Validator::calculateSHA1(const QString& filePath, QString& errorMessage)
{
    return calculateFileChecksum(filePath, SHA1, errorMessage);
}

QString Validator::calculateSHA256(const QString& filePath, QString& errorMessage)
{
    return calculateFileChecksum(filePath, SHA256, errorMessage);
}

QString Validator::calculateCRC32(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Calculating CRC32 for file: " + filePath);
    
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        errorMessage = "Failed to open file: " + file.errorString();
        return QString();
    }
    
    // CRC32 implementation
    quint32 crc = 0xFFFFFFFF;
    const quint32 polynomial = 0xEDB88320;
    
    QByteArray data = file.readAll();
    file.close();
    
    for (int i = 0; i < data.size(); ++i) {
        quint8 byte = static_cast<quint8>(data[i]);
        crc ^= byte;
        for (int j = 0; j < 8; ++j) {
            if (crc & 1) {
                crc = (crc >> 1) ^ polynomial;
            } else {
                crc >>= 1;
            }
        }
    }
    
    return QString::number(crc ^ 0xFFFFFFFF, 16).toUpper().rightJustified(8, '0');
}

bool Validator::validateScatterFileStructure(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Validating scatter file structure: " + filePath);
    
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        errorMessage = "Failed to open scatter file: " + file.errorString();
        return false;
    }
    
    QTextStream stream(&file);
    QString line;
    int lineNumber = 0;
    bool inPartitionSection = false;
    bool hasPartitions = false;
    
    while (!stream.atEnd()) {
        line = stream.readLine();
        lineNumber++;
        
        QString trimmedLine = line.trimmed().toUpper();
        
        // Check for section headers
        if (trimmedLine.startsWith("[PRELOADER]")) {
            inPartitionSection = false;
        } else if (trimmedLine.startsWith("[PARTITION]")) {
            inPartitionSection = true;
            hasPartitions = true;
        } else if (trimmedLine.startsWith("[")) {
            inPartitionSection = false;
        }
        
        // Validate partition entries
        if (inPartitionSection) {
            if (!validateScatterFilePartitionEntry(line, errorMessage)) {
                errorMessage = "Invalid partition entry at line " + QString::number(lineNumber) + ": " + errorMessage;
                file.close();
                return false;
            }
        }
    }
    
    file.close();
    
    if (!hasPartitions) {
        errorMessage = "Scatter file does not contain any partitions";
        return false;
    }
    
    return true;
}

bool Validator::validateScatterFilePartitionEntry(const QString& line, QString& errorMessage)
{
    LOG_DEBUG("Validating scatter file partition entry: " + line);
    
    QString trimmedLine = line.trimmed();
    
    // Skip empty lines and comments
    if (trimmedLine.isEmpty() || trimmedLine.startsWith(";") || trimmedLine.startsWith("#")) {
        return true;
    }
    
    // Check for key-value pairs
    QStringList parts = trimmedLine.split("=", Qt::SkipEmptyParts);
    if (parts.size() != 2) {
        errorMessage = "Invalid key-value format: " + trimmedLine;
        return false;
    }
    
    QString key = parts[0].trimmed().toUpper();
    QString value = parts[1].trimmed();
    
    // Validate known keys
    QStringList validKeys = {
        "PARTITION_INDEX",
        "PARTITION_NAME",
        "FILE_NAME",
        "IS_DOWNLOAD",
        "TYPE",
        "LINEAR_START_ADDR",
        "PHYSICAL_START_ADDR",
        "PARTITION_SIZE",
        "REGION",
        "STORAGE",
        "BOUNDARY_CHECK",
        "IS_RESERVED",
        "OPERATION_TYPE",
        "RESERVED",
        "ENABLE"
    };
    
    if (!validKeys.contains(key)) {
        errorMessage = "Unknown key in partition entry: " + key;
        return false;
    }
    
    // Validate specific key formats
    if (key == "PARTITION_INDEX" || key == "PARTITION_SIZE" || 
        key == "LINEAR_START_ADDR" || key == "PHYSICAL_START_ADDR") {
        if (!validateHexString(value, errorMessage)) {
            errorMessage = "Invalid hex value for key: " + key + " = " + value;
            return false;
        }
    } else if (key == "IS_DOWNLOAD" || key == "BOUNDARY_CHECK" || 
               key == "IS_RESERVED" || key == "ENABLE") {
        QStringList validValues = {"TRUE", "FALSE", "1", "0", "YES", "NO"};
        if (!validValues.contains(value.toUpper())) {
            errorMessage = "Invalid boolean value for key: " + key + " = " + value;
            return false;
        }
    }
    
    return true;
}

bool Validator::validateScatterFileAddresses(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Validating scatter file addresses: " + filePath);
    
    // In a real implementation, we would parse the scatter file
    // and validate that addresses don't overlap and are within valid ranges
    
    // For now, we'll just return true
    return true;
}

bool Validator::validateScatterFileSizes(const QString& filePath, QString& errorMessage)
{
    LOG_DEBUG("Validating scatter file sizes: " + filePath);
    
    // In a real implementation, we would parse the scatter file
    // and validate that partition sizes are valid and don't exceed storage limits
    
    // For now, we'll just return true
    return true;
}

bool Validator::validateFirmwareFilesExist(const QString& scatterFilePath, const QString& firmwareFolder, QString& errorMessage)
{
    LOG_DEBUG("Validating firmware files exist: " + firmwareFolder);
    
    QFile scatterFile(scatterFilePath);
    if (!scatterFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        errorMessage = "Failed to open scatter file: " + scatterFile.errorString();
        return false;
    }
    
    QTextStream stream(&scatterFile);
    QString line;
    bool inPartitionSection = false;
    QStringList missingFiles;
    
    while (!stream.atEnd()) {
        line = stream.readLine();
        QString trimmedLine = line.trimmed().toUpper();
        
        if (trimmedLine.startsWith("[PARTITION]")) {
            inPartitionSection = true;
        } else if (trimmedLine.startsWith("[")) {
            inPartitionSection = false;
        }
        
        if (inPartitionSection) {
            QStringList parts = trimmedLine.split("=", Qt::SkipEmptyParts);
            if (parts.size() == 2) {
                QString key = parts[0].trimmed().toUpper();
                QString value = parts[1].trimmed();
                
                if (key == "FILE_NAME") {
                    QString filePath = firmwareFolder + "/" + value;
                    QFileInfo fileInfo(filePath);
                    if (!fileInfo.exists()) {
                        missingFiles << value;
                    }
                }
            }
        }
    }
    
    scatterFile.close();
    
    if (!missingFiles.isEmpty()) {
        errorMessage = "Missing firmware files: " + missingFiles.join(", ");
        return false;
    }
    
    return true;
}

bool Validator::validateFirmwareFileSizes(const QString& scatterFilePath, const QString& firmwareFolder, QString& errorMessage)
{
    LOG_DEBUG("Validating firmware file sizes: " + firmwareFolder);
    
    // In a real implementation, we would:
    // 1. Parse the scatter file to get expected partition sizes
    // 2. Check the actual sizes of firmware files
    // 3. Compare them and validate
    
    // For now, we'll just return true
    return true;
}

bool Validator::validateFirmwareChecksums(const QString& scatterFilePath, const QString& firmwareFolder, QString& errorMessage)
{
    LOG_DEBUG("Validating firmware checksums: " + firmwareFolder);
    
    // In a real implementation, we would:
    // 1. Parse the scatter file to get expected checksums
    // 2. Calculate checksums for firmware files
    // 3. Compare them
    
    // For now, we'll just return true
    return true;
}

void Validator::setValidationMode(ValidationMode mode)
{
    m_validationMode = mode;
}

Validator::ValidationMode Validator::getValidationMode() const
{
    return m_validationMode;
}

QString Validator::getLastError() const
{
    return m_lastError;
}

int Validator::getLastErrorCode() const
{
    return m_lastErrorCode;
}

void Validator::onValidationFailed(const QString& errorMessage)
{
    LOG_ERROR("Validation failed: " + errorMessage);
    emit validationFailed(errorMessage);
}

void Validator::onValidationSucceeded()
{
    LOG_INFO("Validation succeeded");
    emit validationSucceeded();
}

bool Validator::validateFileExtension(const QString& filePath, const QStringList& validExtensions, QString& errorMessage)
{
    LOG_DEBUG("Validating file extension: " + filePath);
    
    QFileInfo fileInfo(filePath);
    QString extension = fileInfo.suffix().toLower();
    
    for (const QString& validExt : validExtensions) {
        if (extension == validExt.toLower()) {
            return true;
        }
    }
    
    errorMessage = "Invalid file extension: " + extension + ". Valid extensions: " + validExtensions.join(", ");
    return false;
}
