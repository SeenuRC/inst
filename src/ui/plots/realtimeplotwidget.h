#ifndef REALTIMEPLOTWIDGET_H
#define REALTIMEPLOTWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QTimer>
#include <QMap>
#include "qcustomplot.h"
#include "../../core/models/measurementdata.h"

namespace NI {

/**
 * @brief Real-time streaming plot widget with multi-trace support
 *
 * Features:
 * - Real-time data streaming (configurable FPS)
 * - Multi-trace support with legend
 * - Peak markers and annotations
 * - Auto-scaling or fixed ranges
 * - Crosshair cursor with value readout
 * - Optimized for high-frequency updates
 */
class RealTimePlotWidget : public QWidget {
    Q_OBJECT

public:
    enum PlotType {
        Magnitude,      // Standard magnitude plot
        Phase,          // Phase plot
        SmithChart,     // Smith chart (network analyzer)
        Polar,          // Polar plot
        Spectrogram     // Waterfall/spectrogram
    };

    explicit RealTimePlotWidget(PlotType type = Magnitude, QWidget* parent = nullptr);
    ~RealTimePlotWidget();

    // Data input - streaming interface
    void addData(const QVector<double>& keys, const QVector<double>& values, int traceId = 0);
    void addDataPoint(double key, double value, int traceId = 0);
    void setData(const QVector<double>& keys, const QVector<double>& values, int traceId = 0);
    void setData(const MeasurementData& data);

    // Trace management
    int addTrace(const QString& name, const QColor& color = QColor());
    void removeTrace(int traceId);
    void clearTrace(int traceId);
    void clearAllTraces();
    void setTraceVisible(int traceId, bool visible);
    void setTraceStyle(int traceId, QCPGraph::LineStyle style, int width = 2);

    // Markers and annotations
    struct PeakMarker {
        double x;
        double y;
        QString label;
        int traceId;
    };
    void addPeakMarker(const PeakMarker& marker);
    void clearMarkers();
    void enablePeakTracking(bool enable, int traceId = 0);

    // Plot configuration
    void setTitle(const QString& title);
    void setAxesLabels(const QString& xLabel, const QString& yLabel);
    void setRange(double xMin, double xMax, double yMin, double yMax);
    void setAutoScale(bool enabled);
    void setGridEnabled(bool enabled);

    // Real-time streaming configuration
    void setStreamingEnabled(bool enabled);
    void setUpdateRate(int fps);  // 10-60 FPS
    void setBufferSize(int size); // Circular buffer size

    // Export
    QImage toImage(int width = 800, int height = 600);
    void exportToFile(const QString& filePath, int width = 1920, int height = 1080);

    // Styling
    void setTheme(const QString& theme); // "dark", "light", "professional"

    // Public access for advanced configuration
    QCustomPlot* plot() const { return m_plot; }

signals:
    void dataPointAdded(int traceId, double x, double y);
    void peakDetected(int traceId, double x, double y);
    void cursorMoved(double x, double y);

private slots:
    void onReplotTimeout();
    void onMouseMove(QMouseEvent* event);

private:
    void setupPlot();
    void setupDarkTheme();
    void setupLightTheme();
    void setupProfessionalTheme();
    void updatePlot();

    // Auto-scaling
    void autoScaleAxes();

    // Peak detection
    void detectPeaks(int traceId);

    QCustomPlot* m_plot;
    PlotType m_plotType;

    QMap<int, QCPGraph*> m_traces;
    QMap<int, QVector<double>> m_dataKeys;
    QMap<int, QVector<double>> m_dataValues;
    int m_nextTraceId;

    QList<PeakMarker> m_markers;
    bool m_peakTrackingEnabled;
    int m_peakTrackingTraceId;

    // Real-time streaming
    bool m_streamingEnabled;
    QTimer* m_replotTimer;
    int m_updateRate;
    int m_bufferSize;
    bool m_autoScale;

    // Cursor
    QCPItemStraightLine* m_cursorH;
    QCPItemStraightLine* m_cursorV;
    QCPItemText* m_cursorLabel;
};

} // namespace NI

#endif // REALTIMEPLOTWIDGET_H
