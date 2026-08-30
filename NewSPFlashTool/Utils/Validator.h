#ifndef VALIDATOR_H
#define VALIDATOR_H

#include <QObject>
#include <QString>
#include <QRegExp>
#include <QFile>
#include <QFileInfo>
#include <QByteArray>
#include <QCryptographicHash>

class Validator : public QObject
{
    Q_OBJECT

public:
    explicit Validator(QObject *parent = nullptr);
    ~Validator() override;

    // File validation
    bool validateScatterFile(const QString& filePath, QString& errorMessage);
    bool validateFirmwareFile(const QString& filePath, QString& errorMessage);
    bool validateBackupFile(const QString& filePath, QString& errorMessage);
    bool validatePreloaderFile(const QString& filePath, QString& errorMessage);
    bool validateChecksumFile(const QString& filePath, const QString& checksum, QString& errorMessage);

    // Path validation
    bool validatePath(const QString& path, bool isDirectory = false, QString& errorMessage);
    bool validateDirectory(const QString& path, QString& errorMessage);
    bool validateFile(const QString& filePath, QString& errorMessage);
    bool validateFileExists(const QString& filePath, QString& errorMessage);
    bool validateFileSize(const QString& filePath, qint64 maxSize, QString& errorMessage);

    // Format validation
    bool validateHexString(const QString& hexString, QString& errorMessage);
    bool validateDecimalString(const QString& decString, qint64 minValue, qint64 maxValue, QString& errorMessage);
    bool validateAddress(const QString& address, QString& errorMessage);
    bool validateSize(const QString& size, QString& errorMessage);
    bool validatePort(const QString& port, QString& errorMessage);
    bool validateBaudRate(int baudRate, QString& errorMessage);

    // Content validation
    bool validateScatterFileContent(const QString& filePath, QString& errorMessage);
    bool validateFirmwareContent(const QString& filePath, QString& errorMessage);
    bool validateBinaryFile(const QString& filePath, QString& errorMessage);

    // Checksum validation
    enum ChecksumType {
        MD5,
        SHA1,
        SHA256,
        CRC32,
        Custom
    };

    QString calculateFileChecksum(const QString& filePath, ChecksumType type, QString& errorMessage);
    bool verifyFileChecksum(const QString& filePath, const QString& expectedChecksum, ChecksumType type, QString& errorMessage);
    QString calculateMD5(const QString& filePath, QString& errorMessage);
    QString calculateSHA1(const QString& filePath, QString& errorMessage);
    QString calculateSHA256(const QString& filePath, QString& errorMessage);
    QString calculateCRC32(const QString& filePath, QString& errorMessage);

    // Scatter file specific validation
    bool validateScatterFileStructure(const QString& filePath, QString& errorMessage);
    bool validateScatterFilePartitions(const QString& filePath, QString& errorMessage);
    bool validateScatterFileAddresses(const QString& filePath, QString& errorMessage);
    bool validateScatterFileSizes(const QString& filePath, QString& errorMessage);

    // Firmware validation
    bool validateFirmwareFilesExist(const QString& scatterFilePath, const QString& firmwareFolder, QString& errorMessage);
    bool validateFirmwareFileSizes(const QString& scatterFilePath, const QString& firmwareFolder, QString& errorMessage);
    bool validateFirmwareChecksums(const QString& scatterFilePath, const QString& firmwareFolder, QString& errorMessage);

    // Validation modes
    enum ValidationMode {
        Strict,
        Normal,
        Lenient
    };

    void setValidationMode(ValidationMode mode);
    ValidationMode getValidationMode() const;

    // Error handling
    QString getLastError() const;
    int getLastErrorCode() const;

signals:
    void validationFailed(const QString& errorMessage);
    void validationSucceeded();

public slots:
    void onValidationFailed(const QString& errorMessage);
    void onValidationSucceeded();

private:
    // Internal methods
    bool validateScatterFileHeader(const QString& filePath, QString& errorMessage);
    bool validateScatterFilePartitionEntry(const QString& line, QString& errorMessage);
    bool validateFileSignature(const QString& filePath, const QByteArray& expectedSignature, QString& errorMessage);
    bool validateFileMagic(const QString& filePath, const QByteArray& expectedMagic, QString& errorMessage);
    bool validateFileExtension(const QString& filePath, const QStringList& validExtensions, QString& errorMessage);

    // State
    ValidationMode m_validationMode;
    QString m_lastError;
    int m_lastErrorCode;
};

#endif // VALIDATOR_H
