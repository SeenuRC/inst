#include "measurementcontroller.h"
#include <QDebug>

namespace NI {

MeasurementController::MeasurementController(QObject* parent)
    : QObject(parent), m_timer(new QTimer(this)) {

    m_timer->setInterval(100);
    connect(m_timer, &QTimer::timeout, this, &MeasurementController::updateProgress);
}

MeasurementController::~MeasurementController() {
    if (m_timer->isActive()) {
        m_timer->stop();
    }
}

void MeasurementController::setInstrument(Instrument* instrument) {
    if (m_isRunning) {
        abortMeasurement();
    }

    if (m_instrument) {
        disconnect(m_instrument, nullptr, this, nullptr);
    }

    m_instrument = instrument;

    if (m_instrument) {
        connect(m_instrument, &Instrument::dataAvailable,
                this, &MeasurementController::onDataAvailable);
        connect(m_instrument, &Instrument::errorOccurred,
                this, &MeasurementController::errorOccurred);
    }
}

void MeasurementController::configure(const InstrumentConfig& config) {
    m_config = config;

    if (m_instrument) {
        m_instrument->configure(config);
    }
}

void MeasurementController::startMeasurement() {
    if (!m_instrument) {
        emit errorOccurred("No instrument configured");
        return;
    }

    if (!m_instrument->isConnected()) {
        emit errorOccurred("Instrument not connected");
        return;
    }

    m_isRunning = true;
    m_progress = 0;
    m_accumulatedData.clear();

    m_instrument->initiateSweep();
    m_timer->start();

    emit measurementStarted();
}

void MeasurementController::stopMeasurement() {
    if (m_isRunning) {
        m_isRunning = false;
        m_timer->stop();

        if (!m_accumulatedData.isEmpty()) {
            emit measurementComplete(m_accumulatedData);
        }

        emit measurementStopped();
    }
}

void MeasurementController::abortMeasurement() {
    if (m_isRunning) {
        m_isRunning = false;
        m_timer->stop();

        if (m_instrument) {
            m_instrument->abort();
        }

        m_accumulatedData.clear();
        emit measurementStopped();
    }
}

void MeasurementController::updateProgress() {
    if (!m_isRunning) return;

    m_progress += 2;

    if (m_progress >= 100) {
        m_progress = 100;
        stopMeasurement();
    } else {
        emit measurementProgress(m_progress);
    }
}

void MeasurementController::onDataAvailable(const MeasurementData& data) {
    if (m_isRunning) {
        m_accumulatedData = data;
        m_progress = 100;
        stopMeasurement();
    }
}

} // namespace NI
