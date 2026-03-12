#ifndef MEASUREMENTCONTROLLER_H
#define MEASUREMENTCONTROLLER_H

#include <QObject>
#include <QTimer>
#include "../models/instrumentconfig.h"
#include "../models/measurementdata.h"
#include "../../instrument/instrument.h"

namespace NI {

class MeasurementController : public QObject {
    Q_OBJECT

public:
    explicit MeasurementController(QObject* parent = nullptr);
    ~MeasurementController();

    void setInstrument(Instrument* instrument);
    Instrument* instrument() const { return m_instrument; }

    void configure(const InstrumentConfig& config);
    void startMeasurement();
    void stopMeasurement();
    void abortMeasurement();

    bool isRunning() const { return m_isRunning; }
    int progress() const { return m_progress; }

signals:
    void measurementStarted();
    void measurementProgress(int percent);
    void measurementComplete(const MeasurementData& data);
    void measurementStopped();
    void errorOccurred(const QString& error);

private slots:
    void updateProgress();
    void onDataAvailable(const MeasurementData& data);

private:
    Instrument* m_instrument = nullptr;
    InstrumentConfig m_config;
    QTimer* m_timer;
    bool m_isRunning = false;
    int m_progress = 0;
    MeasurementData m_accumulatedData;
};

} // namespace NI

#endif // MEASUREMENTCONTROLLER_H
