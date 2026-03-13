#include "streamingmeasurementcontroller.h"
#include <QDebug>
#include <QtMath>
#include <QRandomGenerator>

namespace NI {

// ============================================================================
// MeasurementWorker class (internal worker)
// ============================================================================

class StreamingMeasurementController::MeasurementWorker : public QObject {
    Q_OBJECT

public:
    MeasurementWorker(StreamingMeasurementController* controller)
        : QObject(controller), m_controller(controller) {}

    void startMeasurement() {
        if (!m_controller->m_instrument && !m_controller->m_demoMode) {
            emit errorOccurred("No instrument configured");
            return;
        }

        if (m_controller->m_instrument && !m_controller->m_instrument->isConnected() && !m_controller->m_demoMode) {
            emit errorOccurred("Instrument not connected");
            return;
        }

        m_running = true;
        m_sweepCount = 0;

        if (m_controller->m_demoMode) {
            runDemoMeasurement();
        } else {
            runInstrumentMeasurement();
        }
    }

    void stop() {
        m_running = false;
    }

    MeasurementData generateDemoData() {
        MeasurementData data;

        double startFreq = m_controller->m_config.startFreqHz;
        double stopFreq = m_controller->m_config.stopFreqHz;
        int numPoints = m_controller->m_config.numPoints;

        data.frequencyHz.reserve(numPoints);
        data.magnitude.reserve(numPoints);
        data.phase.reserve(numPoints);

        double step = (stopFreq - startFreq) / qMax(1, numPoints - 1);

        // Generate demo trace with some variation
        for (int i = 0; i < numPoints; ++i) {
            double freq = startFreq + (i * step);
            data.frequencyHz.append(freq);

            // Simulated magnitude with some peaks
            double mag = -20.0;
            mag += -10.0 * qExp(-qPow((freq - (startFreq + stopFreq) / 2) / ((stopFreq - startFreq) / 4), 2));
            mag += 2.0 * qSin(2 * M_PI * (freq - startFreq) / (stopFreq - startFreq) * 3);
            mag += (QRandomGenerator::global()->bounded(2000) - 1000) / 1000.0;  // Noise

            data.magnitude.append(mag);
            data.phase.append((i * 180.0) / numPoints);

            // Complex for Smith chart
            double magLinear = qPow(10, mag / 20.0);
            double phaseRad = qDegreesToRadians(data.phase.last());
            data.realPart.append(magLinear * qCos(phaseRad));
            data.imagPart.append(magLinear * qSin(phaseRad));
        }

        data.timestamp = QDateTime::currentDateTime();
        data.instrumentId = "DEMO_MODE";
        data.measurementType = "DEMO_TRACE";

        return data;
    }

signals:
    void sweepComplete(const MeasurementData& data);
    void progressUpdate(int percent);
    void errorOccurred(const QString& error);

private:
    void runDemoMeasurement() {
        // Simulated measurement for demo mode
        m_sweepCount++;

        MeasurementData data = generateDemoData();
        emit sweepComplete(data);

        if (m_controller->m_mode == Continuous && m_running) {
            // Continue in continuous mode
            QThread::msleep(100);  // Simulate sweep time
            if (m_running) {
                runDemoMeasurement();
            }
        } else {
            m_running = false;
        }
    }

    void runInstrumentMeasurement() {
        // Real instrument measurement
        m_sweepCount++;

        try {
            m_controller->m_instrument->initiateSweep();
            MeasurementData data = m_controller->m_instrument->fetchSweepData();
            emit sweepComplete(data);

            // Update progress
            int progress = 0;
            if (m_controller->m_mode == Averaged) {
                progress = (m_sweepCount * 100) / m_controller->m_averagingCount;
            } else if (m_controller->m_mode == Gated) {
                progress = (m_sweepCount * 100) / m_controller->m_gateCount;
            } else {
                progress = (m_sweepCount >= 1) ? 100 : 50;
            }
            emit progressUpdate(progress);

            // Continue if needed
            if (m_running) {
                bool shouldContinue = false;

                if (m_controller->m_mode == Continuous) {
                    shouldContinue = true;
                    QThread::msleep(50);  // Brief pause between sweeps
                } else if (m_controller->m_mode == Averaged &&
                          m_sweepCount < m_controller->m_averagingCount) {
                    shouldContinue = true;
                } else if (m_controller->m_mode == Gated &&
                          m_sweepCount < m_controller->m_gateCount) {
                    shouldContinue = true;
                }

                if (shouldContinue) {
                    runInstrumentMeasurement();
                }
            }
        } catch (const std::exception& e) {
            emit errorOccurred(QString(e.what()));
            m_running = false;
        }
    }

    StreamingMeasurementController* m_controller;
    bool m_running = false;
    int m_sweepCount = 0;
};

// ============================================================================
// StreamingMeasurementController class
// ============================================================================

StreamingMeasurementController::StreamingMeasurementController(QObject* parent)
    : QObject(parent)
    , m_worker(nullptr)
    , m_workerThread(nullptr)
    , m_progressTimer(new QTimer(this))
    , m_streamingTimer(new QTimer(this))
    , m_demoMode(false)
    , m_demoStep(0)
{
    // Setup worker thread
    m_workerThread = new QThread(this);
    m_worker = new MeasurementWorker(this);
    m_worker->moveToThread(m_workerThread);

    connect(m_workerThread, &QThread::started, m_worker, [this]() {
        // Worker thread started
    });

    connect(m_worker, &MeasurementWorker::sweepComplete,
            this, &StreamingMeasurementController::onDataAvailable);
    connect(m_worker, &MeasurementWorker::progressUpdate,
            this, &StreamingMeasurementController::measurementProgress);
    connect(m_worker, &MeasurementWorker::errorOccurred,
            this, &StreamingMeasurementController::onInstrumentError);

    // Setup timers
    connect(m_progressTimer, &QTimer::timeout, this, &StreamingMeasurementController::onProgressTimer);
    connect(m_streamingTimer, &QTimer::timeout, this, &StreamingMeasurementController::onStreamingTimer);

    m_progressTimer->setInterval(100);  // 10 FPS for progress updates
    m_streamingTimer->setInterval(m_updateInterval);

    m_workerThread->start();
}

StreamingMeasurementController::~StreamingMeasurementController() {
    abortMeasurement();

    m_workerThread->quit();
    m_workerThread->wait();

    delete m_worker;
}

void StreamingMeasurementController::setInstrument(Instrument* instrument) {
    if (m_isRunning) {
        abortMeasurement();
    }

    if (m_instrument) {
        disconnect(m_instrument, nullptr, this, nullptr);
    }

    m_instrument = instrument;
    m_demoMode = (instrument == nullptr);

    if (m_instrument) {
        connect(m_instrument, &Instrument::dataAvailable,
                this, &StreamingMeasurementController::onDataAvailable);
        connect(m_instrument, &Instrument::errorOccurred,
                this, &StreamingMeasurementController::onInstrumentError);
    }
}

void StreamingMeasurementController::configure(const InstrumentConfig& config) {
    if (!config.isValid()) {
        emit errorOccurred(config.getValidationError());
        return;
    }

    m_config = config;

    if (m_instrument && !m_demoMode) {
        m_instrument->configure(config);
    }
}

void StreamingMeasurementController::setMeasurementMode(MeasurementMode mode) {
    m_mode = mode;
}

void StreamingMeasurementController::setAveragingCount(int count) {
    m_averagingCount = qBound(1, count, 10000);
}

void StreamingMeasurementController::setGateCount(int count) {
    m_gateCount = qBound(1, count, 10000);
}

void StreamingMeasurementController::setUpdateInterval(int ms) {
    m_updateInterval = qBound(10, ms, 1000);
    m_streamingTimer->setInterval(m_updateInterval);
}

void StreamingMeasurementController::startMeasurement() {
    if (m_isRunning) {
        qWarning() << "Measurement already running";
        return;
    }

    if (!m_instrument && !m_demoMode) {
        emit errorOccurred("No instrument configured");
        return;
    }

    m_isRunning = true;
    m_isPaused = false;
    m_progress = 0;
    m_averageBuffer.clear();
    m_accumulatedData.clear();

    updateStatus("Starting measurement...");
    emit measurementStarted();

    m_progressTimer->start();

    if (m_mode == Continuous) {
        m_streamingTimer->start();
    }

    // Start worker
    QMetaObject::invokeMethod(m_worker, "startMeasurement", Qt::QueuedConnection);
}

void StreamingMeasurementController::stopMeasurement() {
    if (!m_isRunning) return;

    m_isRunning = false;
    m_progressTimer->stop();
    m_streamingTimer->stop();

    QMetaObject::invokeMethod(m_worker, "stop", Qt::QueuedConnection);

    if (!m_accumulatedData.isEmpty()) {
        emit measurementComplete(m_accumulatedData);
    }

    updateStatus("Measurement stopped");
    emit measurementStopped();
}

void StreamingMeasurementController::abortMeasurement() {
    if (!m_isRunning) return;

    m_isRunning = false;
    m_isPaused = false;
    m_progressTimer->stop();
    m_streamingTimer->stop();

    QMetaObject::invokeMethod(m_worker, "stop", Qt::QueuedConnection);

    if (m_instrument && !m_demoMode) {
        m_instrument->abort();
    }

    m_averageBuffer.clear();
    m_accumulatedData.clear();

    updateStatus("Measurement aborted");
    emit measurementStopped();
}

void StreamingMeasurementController::pauseMeasurement() {
    if (!m_isRunning || m_isPaused) return;

    m_isPaused = true;
    m_streamingTimer->stop();
    updateStatus("Measurement paused");
    emit measurementPaused();
}

void StreamingMeasurementController::resumeMeasurement() {
    if (!m_isRunning || !m_isPaused) return;

    m_isPaused = false;
    if (m_mode == Continuous) {
        m_streamingTimer->start();
    }
    updateStatus("Measurement resumed");
    emit measurementResumed();
}

MeasurementData StreamingMeasurementController::getCurrentData() const {
    QMutexLocker locker(&m_dataMutex);
    return m_currentData;
}

MeasurementData StreamingMeasurementController::getAccumulatedData() const {
    QMutexLocker locker(&m_dataMutex);
    return m_accumulatedData;
}

void StreamingMeasurementController::setDataCallback(DataCallback callback) {
    m_dataCallback = callback;
}

void StreamingMeasurementController::onProgressTimer() {
    if (m_isRunning && !m_isPaused) {
        // Update progress display
        emit measurementProgress(m_progress.load());
    }
}

void StreamingMeasurementController::onStreamingTimer() {
    if (m_isRunning && !m_isPaused && !m_currentData.isEmpty()) {
        // Emit streaming update for real-time plotting
        emit streamUpdate(m_currentData.frequencyHz, m_currentData.magnitude);
    }
}

void StreamingMeasurementController::onDataAvailable(const MeasurementData& data) {
    if (data.isEmpty()) return;

    QMutexLocker locker(&m_dataMutex);
    m_currentData = data;

    // Handle different measurement modes
    switch (m_mode) {
    case SingleShot:
        m_accumulatedData = data;
        setProgress(100);
        m_isRunning = false;
        m_progressTimer->stop();
        emit measurementComplete(data);
        emit dataAvailable(data);
        break;

    case Continuous:
        // Keep latest data
        m_accumulatedData = data;
        emit dataAvailable(data);
        emit streamUpdate(data.frequencyHz, data.magnitude);
        break;

    case Averaged:
        m_averageBuffer.append(data);
        averageData(data);
        if (m_averageBuffer.size() >= m_averagingCount) {
            m_isRunning = false;
            m_progressTimer->stop();
            emit measurementComplete(m_accumulatedData);
        }
        break;

    case Gated:
        m_averageBuffer.append(data);
        if (m_averageBuffer.size() >= m_gateCount) {
            m_accumulatedData = data;  // Last measurement
            m_isRunning = false;
            m_progressTimer->stop();
            emit measurementComplete(data);
        }
        break;
    }

    // Invoke callback if set
    if (m_dataCallback) {
        m_dataCallback(data);
    }

    locker.unlock();

    // Simple peak detection
    if (!data.magnitude.isEmpty()) {
        auto maxIt = std::max_element(data.magnitude.begin(), data.magnitude.end());
        int maxIdx = std::distance(data.magnitude.begin(), maxIt);
        if (maxIdx < data.frequencyHz.size()) {
            emit peakDetected(data.frequencyHz[maxIdx], data.magnitude[maxIdx]);
        }
    }
}

void StreamingMeasurementController::onInstrumentError(const QString& error) {
    m_isRunning = false;
    m_progressTimer->stop();
    m_streamingTimer->stop();
    updateStatus("Error: " + error);
    emit errorOccurred(error);
}

void StreamingMeasurementController::updateStatus(const QString& status) {
    m_statusText = status;
    qDebug() << "MeasurementController:" << status;
}

void StreamingMeasurementController::setProgress(int progress) {
    m_progress = qBound(0, progress, 100);
}

void StreamingMeasurementController::processDataChunk(const MeasurementData& data) {
    Q_UNUSED(data);
    // Additional processing if needed
}

void StreamingMeasurementController::averageData(const MeasurementData& newData) {
    if (m_averageBuffer.size() == 1) {
        m_accumulatedData = newData;
    } else {
        // Running average
        int n = m_averageBuffer.size();

        if (m_accumulatedData.frequencyHz.isEmpty()) {
            m_accumulatedData.frequencyHz = newData.frequencyHz;
            m_accumulatedData.phase = newData.phase;
            m_accumulatedData.realPart = newData.realPart;
            m_accumulatedData.imagPart = newData.imagPart;
        }

        if (m_accumulatedData.magnitude.size() == newData.magnitude.size()) {
            for (int i = 0; i < newData.magnitude.size(); ++i) {
                double sum = m_accumulatedData.magnitude[i] * (n - 1) + newData.magnitude[i];
                m_accumulatedData.magnitude[i] = sum / n;
            }
        } else {
            m_accumulatedData.magnitude = newData.magnitude;
        }
    }

    setProgress((m_averageBuffer.size() * 100) / m_averagingCount);
}

} // namespace NI

#include "streamingmeasurementcontroller.moc"
