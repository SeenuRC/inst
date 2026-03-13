#include "networkanalyzer.h"
#include "scpicommands.h"
#include "../visa/visaexception.h"
#include <QDebug>
#include <QThread>
#include <QtMath>

namespace NI {

NetworkAnalyzer::NetworkAnalyzer(QObject* parent)
    : Instrument(parent), m_visa(new VisaSession()) {
}

NetworkAnalyzer::~NetworkAnalyzer() {
    disconnect();
    delete m_visa;
}

bool NetworkAnalyzer::connect(const QString& address) {
    try {
        if (m_visa->open(address)) {
            m_instrumentId = m_visa->query(SCPI::idQuery());
            emit connectionStateChanged(true);
            qDebug() << "Connected to NA:" << m_instrumentId;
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

void NetworkAnalyzer::disconnect() {
    if (isConnected()) {
        m_visa->close();
        m_instrumentId.clear();
        emit connectionStateChanged(false);
    }
}

bool NetworkAnalyzer::isConnected() const {
    return m_visa->isOpen();
}

QString NetworkAnalyzer::getIdentification() {
    return m_instrumentId;
}

void NetworkAnalyzer::reset() {
    if (isConnected()) {
        m_visa->write(SCPI::reset());
        QThread::msleep(500);
    }
}

void NetworkAnalyzer::configure(const InstrumentConfig& config) {
    if (!isConnected()) {
        setError("Not connected to instrument");
        return;
    }

    m_config = config;

    try {
        m_visa->write(SCPI::setStartStopFreq(config.startFreqHz, config.stopFreqHz));
        m_visa->write(SCPI::setSweepPoints(config.numPoints));
        setSParameter(m_currentSParam);
        m_visa->write(SCPI::setRefLevel(config.refLevel));
        m_visa->write(SCPI::setRBW(config.rbwHz));
        m_visa->write(SCPI::setFormatAscii());

        qDebug() << "Network Analyzer configured";
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
    }
}

void NetworkAnalyzer::setSParameter(int sParam) {
    if (!isConnected()) return;

    m_currentSParam = sParam;

    try {
        m_visa->write(SCPI::setSParameter(sParam));
        m_visa->write(SCPI::selectMeasurement("MEAS"));

        qDebug() << "Set S-parameter: S" << (sParam / 10) << (sParam % 10);
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
    }
}

void NetworkAnalyzer::initiateSweep() {
    if (!isConnected()) {
        setError("Not connected to instrument");
        return;
    }

    try {
        m_visa->write(SCPI::initiateImmediate());
        qDebug() << "NA Sweep initiated";
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
    }
}

MeasurementData NetworkAnalyzer::fetchSweepData() {
    MeasurementData data;

    if (!isConnected()) {
        setError("Not connected to instrument");
        return data;
    }

    try {
        m_visa->write(SCPI::setMeasurementFormat("MLOG"));
        QString magResponse = m_visa->query(SCPI::fetch());
        QStringList magValues = magResponse.split(',', Qt::SkipEmptyParts);

        m_visa->write(SCPI::setMeasurementFormat("PHAS"));
        QString phaseResponse = m_visa->query(SCPI::fetch());
        QStringList phaseValues = phaseResponse.split(',', Qt::SkipEmptyParts);

        double startFreq = m_config.startFreqHz;
        double stopFreq = m_config.stopFreqHz;
        int numPoints = m_config.numPoints;
        double step = (stopFreq - startFreq) / qMax(1, numPoints - 1);

        data.frequencyHz.reserve(numPoints);
        data.magnitude.reserve(numPoints);
        data.phase.reserve(numPoints);

        int count = qMin(magValues.size(), phaseValues.size());
        for (int i = 0; i < numPoints && i < count; ++i) {
            data.frequencyHz.append(startFreq + (i * step));
            data.magnitude.append(magValues[i].trimmed().toDouble());
            data.phase.append(phaseValues[i].trimmed().toDouble());

            double magLinear = qPow(10, data.magnitude.last() / 20.0);
            double phaseRad = qDegreesToRadians(data.phase.last());
            data.realPart.append(magLinear * qCos(phaseRad));
            data.imagPart.append(magLinear * qSin(phaseRad));
        }

        data.timestamp = QDateTime::currentDateTime();
        data.instrumentId = m_instrumentId;
        data.measurementType = QString("NA_S%1%2").arg(m_currentSParam / 10).arg(m_currentSParam % 10);

        emit dataAvailable(data);
        return data;
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
        return data;
    }
}

void NetworkAnalyzer::abort() {
    if (isConnected()) {
        try {
            m_visa->write("ABORT");
        } catch (...) {
        }
    }
}

QString NetworkAnalyzer::getLastError() const {
    return m_lastError;
}

void NetworkAnalyzer::setError(const QString& error) {
    m_lastError = error;
    qWarning() << "NetworkAnalyzer error:" << error;
}

} // namespace NI
