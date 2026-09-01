#ifndef NEURALFLASHFEATURE_H
#define NEURALFLASHFEATURE_H

#include <QObject>
#include <QString>
#include <QVector>

class NeuralFlashFeature : public QObject
{
    Q_OBJECT

public:
    explicit NeuralFlashFeature(QObject *parent = nullptr);
    ~NeuralFlashFeature();

    // Neural network operations
    bool loadModel(const QString &modelPath);
    bool trainModel(const QStringList &trainingData, int epochs = 100);
    QVector<double> predictOptimalSettings(const QString &firmwarePath);
    bool optimizeFlashProcess(const QString &firmwarePath);

    // Model information
    QString getModelPath() const;
    int getModelVersion() const;
    QStringList getSupportedArchitectures() const;
    double getPredictionAccuracy() const;

    // Training statistics
    int getTrainingIterations() const;
    double getTrainingLoss() const;
    bool isModelLoaded() const;

signals:
    void modelLoaded(bool success, const QString &modelName);
    void trainingStarted(int epochs);
    void trainingProgress(int percentage, double loss);
    void trainingComplete(double finalAccuracy);
    void predictionReady(const QVector<double> &settings);
    void optimizationComplete(bool success, double improvement);
    void neuralError(const QString &error);

public slots:
    void onModelLoadRequest(const QString &path);
    void onTrainingRequest(const QStringList &data, int epochs);
    void onPredictionRequest(const QString &firmwarePath);

private:
    QString m_modelPath;
    int m_modelVersion;
    QStringList m_supportedArchitectures;
    double m_predictionAccuracy;
    int m_trainingIterations;
    double m_trainingLoss;
    bool m_modelLoaded;
    QVector<double> m_lastPrediction;

    // Helper methods
    bool validateModelFile(const QString &path);
    QVector<double> processInput(const QString &firmwarePath);
    void updateTrainingStatistics(double loss);
};

#endif // NEURALFLASHFEATURE_H
