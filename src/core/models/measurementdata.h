#ifndef MEASUREMENTDATA_H
#define MEASUREMENTDATA_H

#include <QVector>
#include <QDateTime>
#include <QString>

namespace NI {

struct MeasurementData {
    // Frequency axis (Hz)
    QVector<double> frequencyHz;

    // Magnitude data (dB)
    QVector<double> magnitude;

    // Phase data (degrees) - for Network Analyzer
    QVector<double> phase;

    // Complex data for Smith chart - for Network Analyzer
    QVector<double> realPart;
    QVector<double> imagPart;

    // Metadata
    QDateTime timestamp;
    QString instrumentId;
    QString measurementType;  // "SA_MAGNITUDE", "NA_S11", etc.

    // Utility methods
    bool isEmpty() const {
        return frequencyHz.isEmpty() && magnitude.isEmpty();
    }

    void clear() {
        frequencyHz.clear();
        magnitude.clear();
        phase.clear();
        realPart.clear();
        imagPart.clear();
        timestamp = QDateTime();
        instrumentId.clear();
        measurementType.clear();
    }

    int pointCount() const {
        return frequencyHz.size();
    }
};

} // namespace NI

#endif // MEASUREMENTDATA_H
