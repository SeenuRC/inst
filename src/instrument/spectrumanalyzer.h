#ifndef SPECTRUMANALYZER_H
#define SPECTRUMANALYZER_H

#include "instrument.h"
#include "../visa/visassession.h"

namespace NI {

class SpectrumAnalyzer : public Instrument {
    Q_OBJECT

public:
    explicit SpectrumAnalyzer(QObject* parent = nullptr);
    ~SpectrumAnalyzer() override;

    bool connect(const QString& address) override;
    void disconnect() override;
    bool isConnected() const override;

    QString getIdentification() override;
    void reset() override;

    void configure(const InstrumentConfig& config) override;
    void initiateSweep() override;
    MeasurementData fetchSweepData() override;
    void abort() override;

    QString getLastError() const override;
    QString getInstrumentType() const override { return "Spectrum Analyzer"; }

private:
    VisaSession* m_visa;
    QString m_lastError;
    QString m_instrumentId;
    InstrumentConfig m_config;

    void setError(const QString& error);
};

} // namespace NI

#endif // SPECTRUMANALYZER_H
