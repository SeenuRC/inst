#ifndef EXPORTMANAGER_H
#define EXPORTMANAGER_H

#include <QObject>
#include <QString>
#include "../models/measurementdata.h"
#include "../models/exportsettings.h"

namespace NI {

class ExportManager : public QObject {
    Q_OBJECT

public:
    explicit ExportManager(QObject* parent = nullptr);
    ~ExportManager();

    bool exportToCsv(const MeasurementData& data, const QString& filePath,
                     bool includeMetadata = true);

    bool exportToImage(const MeasurementData& data, const QString& filePath,
                       const QString& format = "PNG",
                       int width = 800, int height = 600);

    QString lastError() const { return m_lastError; }

signals:
    void exportProgress(int percent);
    void exportComplete(const QString& filePath);
    void exportFailed(const QString& error);

private:
    QString m_lastError;
    QString generateCsvContent(const MeasurementData& data, bool includeMetadata);
    static QString formatFrequency(double hz);
};

} // namespace NI

#endif // EXPORTMANAGER_H
