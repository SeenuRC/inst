#include "spectrumanalyzer.h"
#include "scpicommands.h"
#include "../visa/visaexception.h"
#include <QDebug>
#include <QThread>

namespace NI {

SpectrumAnalyzer::SpectrumAnalyzer(QObject* parent)
    : Instrument(parent), m_visa(new VisaSession()) {
}

SpectrumAnalyzer::~SpectrumAnalyzer() {
    disconnect();
    delete m_visa;
}

bool SpectrumAnalyzer::connect(const QString& address) {
    try {
        if (m_visa->open(address)) {
            m_instrumentId = m_visa->query(SCPI::idQuery());
            emit connectionStateChanged(true);
            qDebug() << "Connected to:" << m_instrumentId;
            return true;
        }
        setError(m_visa->getLastError());
        return false;
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
        return false;
    }
}

void SpectrumAnalyzer::disconnect() {
    if (isConnected()) {
        m_visa->close();
        m_instrumentId.clear();
        emit connectionStateChanged(false);
    }
}

bool SpectrumAnalyzer::isConnected() const {
    return m_visa->isOpen();
}

QString SpectrumAnalyzer::getIdentification() {
    return m_instrumentId;
}

void SpectrumAnalyzer::reset() {
    if (isConnected()) {
        m_visa->write(SCPI::reset());
        QThread::msleep(500);
    }
}

void SpectrumAnalyzer::configure(const InstrumentConfig& config) {
    if (!isConnected()) {
        setError("Not connected to instrument");
        return;
    }

    m_config = config;

    try {
        m_visa->write(SCPI::setStartStopFreq(config.startFreqHz, config.stopFreqHz));
        m_visa->write(SCPI::setSweepPoints(config.numPoints));
        m_visa->write(SCPI::setRefLevel(config.refLevel));
        m_visa->write(SCPI::setAttenuation(config.attenuation));
        m_visa->write(SCPI::setScale(config.scalePerDiv));
        m_visa->write(SCPI::setRBW(config.rbwHz));
        m_visa->write(SCPI::setVBW(config.vbwHz));
        m_visa->write(SCPI::setDetector(config.detectorType));
        m_visa->write(SCPI::setTriggerMode(config.triggerMode));
        m_visa->write(SCPI::setFormatAscii());

        qDebug() << "Instrument configured";
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
    }
}

void SpectrumAnalyzer::initiateSweep() {
    if (!isConnected()) {
        setError("Not connected to instrument");
        return;
    }

    try {
        m_visa->write(SCPI::initiateImmediate());
        qDebug() << "Sweep initiated";
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
    }
}

MeasurementData SpectrumAnalyzer::fetchSweepData() {
    MeasurementData data;

    if (!isConnected()) {
        setError("Not connected to instrument");
        return data;
    }

    try {
        QString response = m_visa->query(SCPI::fetch());
        QStringList values = response.split(',', Qt::SkipEmptyParts);

        double startFreq = m_config.startFreqHz;
        double stopFreq = m_config.stopFreqHz;
        int numPoints = m_config.numPoints;
        double step = (stopFreq - startFreq) / qMax(1, numPoints - 1);

        data.frequencyHz.reserve(numPoints);
        data.magnitude.reserve(values.size());

        for (int i = 0; i < numPoints && i < values.size(); ++i) {
            data.frequencyHz.append(startFreq + (i * step));
            data.magnitude.append(values[i].trimmed().toDouble());
        }

        data.timestamp = QDateTime::currentDateTime();
        data.instrumentId = m_instrumentId;
        data.measurementType = "SA_MAGNITUDE";

        emit dataAvailable(data);
        return data;
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
        return data;
    }
}

void SpectrumAnalyzer::abort() {
    if (isConnected()) {
        try {
            m_visa->write("ABORT");
        } catch (...) {
        }
    }
}

QString SpectrumAnalyzer::getLastError() const {
    return m_lastError;
}

void SpectrumAnalyzer::setError(const QString& error) {
    m_lastError = error;
    qWarning() << "SpectrumAnalyzer error:" << error;
}

} // namespace NI
