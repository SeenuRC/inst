#ifndef NETWORKANALYZER_H
#define NETWORKANALYZER_H

#include "instrument.h"
#include "../visa/visassession.h"

namespace NI {

class NetworkAnalyzer : public Instrument {
    Q_OBJECT

public:
    explicit NetworkAnalyzer(QObject* parent = nullptr);
    ~NetworkAnalyzer() override;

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
    QString getInstrumentType() const override { return "Network Analyzer"; }

    void setSParameter(int sParam);

private:
    VisaSession* m_visa;
    QString m_lastError;
    QString m_instrumentId;
    InstrumentConfig m_config;
    int m_currentSParam = 11;

    void setError(const QString& error);
};

} // namespace NI

#endif // NETWORKANALYZER_H
