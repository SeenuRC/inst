#ifndef INSTRUMENT_H
#define INSTRUMENT_H

#include <QObject>
#include <QString>
#include "../core/models/instrumentconfig.h"
#include "../core/models/measurementdata.h"

namespace NI {

class Instrument : public QObject {
    Q_OBJECT

public:
    explicit Instrument(QObject* parent = nullptr);
    virtual ~Instrument() = default;

    virtual bool connect(const QString& address) = 0;
    virtual void disconnect() = 0;
    virtual bool isConnected() const = 0;

    virtual QString getIdentification() = 0;
    virtual void reset() = 0;

    virtual void configure(const InstrumentConfig& config) = 0;
    virtual void initiateSweep() = 0;
    virtual MeasurementData fetchSweepData() = 0;
    virtual void abort() = 0;

    virtual QString getLastError() const = 0;
    virtual QString getInstrumentType() const = 0;

signals:
    void connectionStateChanged(bool connected);
    void sweepProgress(int percent);
    void errorOccurred(const QString& error);
    void dataAvailable(const MeasurementData& data);
};

} // namespace NI

#endif // INSTRUMENT_H
