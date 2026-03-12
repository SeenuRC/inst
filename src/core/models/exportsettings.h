#ifndef EXPORTSETTINGS_H
#define EXPORTSETTINGS_H

#include <QString>

namespace NI {

struct ExportSettings {
    QString csvPath;
    QString imagePath;
    QString imageFormat = "PNG";  // "PNG" or "SVG"
    bool includeMetadata = true;
    bool includeTimestamp = true;

    // File naming helper
    static QString generateDefaultBaseName(const QString& instrumentId,
                                           const QString& measurementType) {
        QString base = instrumentId.isEmpty() ? "measurement" : instrumentId;
        base = base.simplified().remove(' ').remove(':');
        base += "_" + measurementType;
        base += "_" + QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
        return base;
    }
};

} // namespace NI

#endif // EXPORTSETTINGS_H
