#ifndef STREAMINGMEASUREMENTCONTROLLER_H
#define STREAMINGMEASUREMENTCONTROLLER_H

#include <QObject>
#include <QTimer>
#include <QThread>
#include <QQueue>
#include <QMutex>
#include <atomic>
#include <functional>
#include "../models/instrumentconfig.h"
#include "../models/measurementdata.h"
#include "../../instrument/instrument.h"

namespace NI {

/**
 * @brief Streaming measurement controller with real-time data support
 *
 * Features:
 * - Real-time data streaming with configurable update intervals
 * - Background thread for VISA operations
 * - Continuous sweep mode support
 * - Data buffering and aggregation
 * - Progress tracking with actual measurement status
 * - Cancellation support
 */
class StreamingMeasurementController : public QObject {
    Q_OBJECT

public:
    enum MeasurementMode {
        SingleShot,      // Single measurement, stop when complete
        Continuous,      // Continuous streaming, user stops manually
        Gated,           // Gated measurements (count or time-based)
        Averaged         // Multiple sweeps averaged together
    };

    explicit StreamingMeasurementController(QObject* parent = nullptr);
    ~StreamingMeasurementController();

    // Configuration
    void setInstrument(Instrument* instrument);
    Instrument* instrument() const { return m_instrument; }

    void configure(const InstrumentConfig& config);
    void setMeasurementMode(MeasurementMode mode);
    void setAveragingCount(int count);  // For Averaged mode
    void setGateCount(int count);       // For Gated mode
    void setUpdateInterval(int ms);     // Stream update interval

    // Control
    void startMeasurement();
    void stopMeasurement();
    void abortMeasurement();
    void pauseMeasurement();
    void resumeMeasurement();

    // Status
    bool isRunning() const { return m_isRunning; }
    bool isPaused() const { return m_isPaused; }
    int progress() const { return m_progress; }
    MeasurementMode mode() const { return m_mode; }
    QString statusText() const { return m_statusText; }

    // Data access (thread-safe)
    MeasurementData getCurrentData() const;
    MeasurementData getAccumulatedData() const;

    // Callback registration for real-time processing
    using DataCallback = std::function<void(const MeasurementData&)>;
    void setDataCallback(DataCallback callback);

signals:
    void measurementStarted();
    void measurementProgress(int percent);
    void measurementComplete(const MeasurementData& data);
    void measurementStopped();
    void measurementPaused();
    void measurementResumed();
    void errorOccurred(const QString& error);

    // Real-time streaming signals
    void dataAvailable(const MeasurementData& data);
    void streamUpdate(const QVector<double>& frequencies, const QVector<double>& magnitudes);
    void peakDetected(double frequency, double magnitude);

private slots:
    void onProgressTimer();
    void onStreamingTimer();
    void onDataAvailable(const MeasurementData& data);
    void onInstrumentError(const QString& error);

private:
    void updateStatus(const QString& status);
    void setProgress(int progress);
    void processDataChunk(const MeasurementData& data);
    void averageData(const MeasurementData& newData);
    MeasurementData generateDemoData() const;

    // Worker thread for VISA operations
    class MeasurementWorker;
    MeasurementWorker* m_worker;
    QThread* m_workerThread;

    // Instrument and configuration
    Instrument* m_instrument = nullptr;
    InstrumentConfig m_config;
    MeasurementMode m_mode = SingleShot;
    int m_averagingCount = 1;
    int m_gateCount = 1;
    int m_updateInterval = 100;  // 100ms default

    // State
    std::atomic<bool> m_isRunning{false};
    std::atomic<bool> m_isPaused{false};
    std::atomic<int> m_progress{0};
    QString m_statusText;

    // Data storage (thread-safe)
    mutable QMutex m_dataMutex;
    MeasurementData m_currentData;
    MeasurementData m_accumulatedData;
    QVector<MeasurementData> m_averageBuffer;

    // Timers
    QTimer* m_progressTimer;
    QTimer* m_streamingTimer;

    // Callbacks
    DataCallback m_dataCallback;

    // Demo mode
    bool m_demoMode = false;
    int m_demoStep = 0;
};

} // namespace NI

#endif // STREAMINGMEASUREMENTCONTROLLER_H
