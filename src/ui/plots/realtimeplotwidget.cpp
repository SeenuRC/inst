#include "realtimeplotwidget.h"
#include <QMouseEvent>
#include <QDebug>

namespace NI {

RealTimePlotWidget::RealTimePlotWidget(PlotType type, QWidget* parent)
    : QWidget(parent)
    , m_plotType(type)
    , m_nextTraceId(0)
    , m_peakTrackingEnabled(false)
    , m_peakTrackingTraceId(0)
    , m_streamingEnabled(false)
    , m_replotTimer(new QTimer(this))
    , m_updateRate(30)  // 30 FPS default
    , m_bufferSize(10000)  // 10k points per trace
    , m_autoScale(true)
    , m_cursorH(nullptr)
    , m_cursorV(nullptr)
    , m_cursorLabel(nullptr)
{
    auto* layout = new QVBoxLayout(this);
    layout->addWidget(m_plot = new QCustomPlot(this));
    layout->setContentsMargins(0, 0, 0, 0);

    setupPlot();
    setupProfessionalTheme();

    // Real-time update timer
    connect(m_replotTimer, &QTimer::timeout, this, &RealTimePlotWidget::onReplotTimeout);

    // Mouse tracking for cursor
    m_plot->setMouseTracking(true);
    connect(m_plot, static_cast<void (QCustomPlot::*)(QMouseEvent*)>(&QCustomPlot::mouseMove),
            this, &RealTimePlotWidget::onMouseMove);
}

RealTimePlotWidget::~RealTimePlotWidget() {
    if (m_replotTimer->isActive()) {
        m_replotTimer->stop();
    }
}

void RealTimePlotWidget::setupPlot() {
    // Configure based on plot type
    switch (m_plotType) {
    case Magnitude:
        m_plot->xAxis->setLabel("Frequency (Hz)");
        m_plot->yAxis->setLabel("Amplitude (dB)");
        break;
    case Phase:
        m_plot->xAxis->setLabel("Frequency (Hz)");
        m_plot->yAxis->setLabel("Phase (degrees)");
        break;
    case SmithChart:
        m_plot->xAxis->setLabel("Real");
        m_plot->yAxis->setLabel("Imaginary");
        break;
    case Spectrogram:
        m_plot->xAxis->setLabel("Frequency (Hz)");
        m_plot->yAxis->setLabel("Time");
        break;
    default:
        break;
    }

    // Enable interactions
    m_plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);

    // Default trace
    addTrace("Trace 0", QColor(0, 212, 255));
}

void RealTimePlotWidget::setupDarkTheme() {
    m_plot->setBackground(QBrush(QColor(30, 30, 46)));

    // Axis styling
    QPen axisPen(QColor(180, 180, 200));
    QPen tickPen(QColor(180, 180, 200));
    QPen subTickPen(QColor(100, 100, 120));
    QColor labelColor(200, 200, 220);
    QColor tickLabelColor(180, 180, 200);

    m_plot->xAxis->setBasePen(axisPen);
    m_plot->xAxis->setTickPen(tickPen);
    m_plot->xAxis->setSubTickPen(subTickPen);
    m_plot->xAxis->setLabelColor(labelColor);
    m_plot->xAxis->setTickLabelColor(tickLabelColor);

    m_plot->yAxis->setBasePen(axisPen);
    m_plot->yAxis->setTickPen(tickPen);
    m_plot->yAxis->setSubTickPen(subTickPen);
    m_plot->yAxis->setLabelColor(labelColor);
    m_plot->yAxis->setTickLabelColor(tickLabelColor);

    // Grid
    QPen gridPen(QColor(60, 60, 80), 1, Qt::DotLine);
    m_plot->xAxis->grid()->setPen(gridPen);
    m_plot->yAxis->grid()->setPen(gridPen);
}

void RealTimePlotWidget::setupLightTheme() {
    m_plot->setBackground(QBrush(QColor(255, 255, 255)));

    QPen axisPen(QColor(0, 0, 0));
    QPen gridPen(QColor(200, 200, 200), 1, Qt::DotLine);

    m_plot->xAxis->setBasePen(axisPen);
    m_plot->yAxis->setBasePen(axisPen);
    m_plot->xAxis->setLabelColor(QColor(0, 0, 0));
    m_plot->yAxis->setLabelColor(QColor(0, 0, 0));
    m_plot->xAxis->setTickLabelColor(QColor(0, 0, 0));
    m_plot->yAxis->setTickLabelColor(QColor(0, 0, 0));

    m_plot->xAxis->grid()->setPen(gridPen);
    m_plot->yAxis->grid()->setPen(gridPen);
}

void RealTimePlotWidget::setupProfessionalTheme() {
    // Professional dark theme optimized for instrument displays
    m_plot->setBackground(QBrush(QColor(25, 25, 35)));

    QColor axisColor(180, 180, 190);
    QColor gridColor(50, 50, 65);
    QColor textColor(220, 220, 230);

    m_plot->xAxis->setBasePen(QPen(axisColor, 1));
    m_plot->xAxis->setTickPen(QPen(axisColor, 1));
    m_plot->xAxis->setSubTickPen(QPen(QColor(80, 80, 100), 1));
    m_plot->xAxis->setLabelColor(textColor);
    m_plot->xAxis->setTickLabelColor(textColor);
    m_plot->xAxis->setTickLabelFont(QFont("Segoe UI", 9));

    m_plot->yAxis->setBasePen(QPen(axisColor, 1));
    m_plot->yAxis->setTickPen(QPen(axisColor, 1));
    m_plot->yAxis->setSubTickPen(QPen(QColor(80, 80, 100), 1));
    m_plot->yAxis->setLabelColor(textColor);
    m_plot->yAxis->setTickLabelColor(textColor);
    m_plot->yAxis->setTickLabelFont(QFont("Segoe UI", 9));

    m_plot->xAxis->grid()->setPen(QPen(gridColor, 1, Qt::DotLine));
    m_plot->yAxis->grid()->setPen(QPen(gridColor, 1, Qt::DotLine));
    m_plot->xAxis->grid()->setSubGridVisible(false);
    m_plot->yAxis->grid()->setSubGridVisible(false);
}

void RealTimePlotWidget::addData(const QVector<double>& keys, const QVector<double>& values, int traceId) {
    if (!m_traces.contains(traceId)) {
        addTrace(QString("Trace %1").arg(traceId));
    }

    // Add to buffer
    m_dataKeys[traceId].append(keys);
    m_dataValues[traceId].append(values);

    // Apply circular buffer
    if (m_dataKeys[traceId].size() > m_bufferSize) {
        int excess = m_dataKeys[traceId].size() - m_bufferSize;
        m_dataKeys[traceId].remove(0, excess);
        m_dataValues[traceId].remove(0, excess);
    }

    // Update graph data
    m_traces[traceId]->setData(m_dataKeys[traceId], m_dataValues[traceId]);

    // Trigger update if not streaming
    if (!m_streamingEnabled) {
        m_plot->replot();
    }

    emit dataPointAdded(traceId, keys.last(), values.last());
}

void RealTimePlotWidget::addDataPoint(double key, double value, int traceId) {
    addData(QVector<double>{key}, QVector<double>{value}, traceId);
}

void RealTimePlotWidget::setData(const QVector<double>& keys, const QVector<double>& values, int traceId) {
    if (!m_traces.contains(traceId)) {
        addTrace(QString("Trace %1").arg(traceId));
    }

    m_dataKeys[traceId] = keys;
    m_dataValues[traceId] = values;
    m_traces[traceId]->setData(keys, values);

    if (m_autoScale) {
        autoScaleAxes();
    }

    if (!m_streamingEnabled) {
        m_plot->replot();
    }
}

void RealTimePlotWidget::setData(const MeasurementData& data) {
    if (data.frequencyHz.isEmpty()) return;

    setData(data.frequencyHz, data.magnitude, 0);

    if (!data.phase.isEmpty() && m_traces.size() > 1) {
        setData(data.frequencyHz, data.phase, 1);
    }
}

int RealTimePlotWidget::addTrace(const QString& name, const QColor& color) {
    int id = m_nextTraceId++;

    QCPGraph* graph = m_plot->addGraph();
    graph->setName(name);
    graph->setPen(QPen(color, 2));
    graph->setLineStyle(QCPGraph::lsLine);

    m_traces[id] = graph;
    m_dataKeys[id] = QVector<double>();
    m_dataValues[id] = QVector<double>();

    // Update legend
    m_plot->legend->setVisible(true);
    m_plot->legend->setBrush(QBrush(QColor(40, 40, 50, 200)));
    m_plot->legend->setBorderPen(QPen(QColor(80, 80, 100)));
    m_plot->legend->setTextColor(QColor(220, 220, 230));
    m_plot->axisRect()->insetLayout()->setInsetAlignment(0, Qt::AlignTop | Qt::AlignRight);

    m_plot->replot();
    return id;
}

void RealTimePlotWidget::removeTrace(int traceId) {
    if (m_traces.contains(traceId)) {
        m_plot->removeGraph(m_traces[traceId]);
        m_traces.remove(traceId);
        m_dataKeys.remove(traceId);
        m_dataValues.remove(traceId);
        m_plot->replot();
    }
}

void RealTimePlotWidget::clearTrace(int traceId) {
    if (m_traces.contains(traceId)) {
        m_dataKeys[traceId].clear();
        m_dataValues[traceId].clear();
        m_traces[traceId]->setData(QVector<double>(), QVector<double>());
        m_plot->replot();
    }
}

void RealTimePlotWidget::clearAllTraces() {
    for (auto it = m_traces.begin(); it != m_traces.end(); ++it) {
        it.value()->setData(QVector<double>(), QVector<double>());
        m_dataKeys[it.key()].clear();
        m_dataValues[it.key()].clear();
    }
    m_plot->replot();
}

void RealTimePlotWidget::setTraceVisible(int traceId, bool visible) {
    if (m_traces.contains(traceId)) {
        m_traces[traceId]->setVisible(visible);
        m_plot->replot();
    }
}

void RealTimePlotWidget::setTraceStyle(int traceId, QCPGraph::LineStyle style, int width) {
    if (m_traces.contains(traceId)) {
        m_traces[traceId]->setLineStyle(style);
        m_traces[traceId]->setPen(QPen(m_traces[traceId]->pen().color(), width));
        m_plot->replot();
    }
}

void RealTimePlotWidget::addPeakMarker(const PeakMarker& marker) {
    m_markers.append(marker);

    // Create visual marker
    QCPItemEllipse* ellipse = new QCPItemEllipse(m_plot);
    ellipse->topLeft->setCoords(marker.x - 0.02 * (m_plot->xAxis->range().size()),
                                 marker.y + 0.05 * (m_plot->yAxis->range().size()));
    ellipse->bottomRight->setCoords(marker.x + 0.02 * (m_plot->xAxis->range().size()),
                                    marker.y - 0.05 * (m_plot->yAxis->range().size()));
    ellipse->setPen(QPen(QColor(255, 200, 0), 2));
    ellipse->setBrush(QBrush(QColor(255, 200, 0, 100)));

    QCPItemText* label = new QCPItemText(m_plot);
    label->position->setCoords(marker.x, marker.y + 0.08 * (m_plot->yAxis->range().size()));
    label->setText(marker.label);
    label->setColor(QColor(255, 200, 0));
    label->setFont(QFont("Segoe UI", 8));

    m_plot->replot();
}

void RealTimePlotWidget::clearMarkers() {
    m_plot->clearItems();
    m_markers.clear();

    // Recreate cursor if exists
    if (m_cursorH && m_cursorV && m_cursorLabel) {
        m_cursorH = new QCPItemStraightLine(m_plot);
        m_cursorV = new QCPItemStraightLine(m_plot);
        m_cursorLabel = new QCPItemText(m_plot);
        m_cursorH->setPen(QPen(QColor(255, 255, 255, 100), 1, Qt::DashLine));
        m_cursorV->setPen(QPen(QColor(255, 255, 255, 100), 1, Qt::DashLine));
        m_cursorLabel->setColor(QColor(255, 255, 255));
    }

    m_plot->replot();
}

void RealTimePlotWidget::enablePeakTracking(bool enable, int traceId) {
    m_peakTrackingEnabled = enable;
    m_peakTrackingTraceId = traceId;

    if (enable && m_traces.contains(traceId)) {
        detectPeaks(traceId);
    } else {
        clearMarkers();
    }
}

void RealTimePlotWidget::setTitle(const QString& title) {
    if (m_plot->plotLayout()->rowCount() == 1) {
        m_plot->plotLayout()->insertRow(0);
    }
    QCPTextElement* titleElem = new QCPTextElement(m_plot, title, QFont("Segoe UI", 12, QFont::Bold));
    titleElem->setTextColor(QColor(220, 220, 230));
    m_plot->plotLayout()->addElement(0, 0, titleElem);
    m_plot->replot();
}

void RealTimePlotWidget::setAxesLabels(const QString& xLabel, const QString& yLabel) {
    m_plot->xAxis->setLabel(xLabel);
    m_plot->yAxis->setLabel(yLabel);
    m_plot->replot();
}

void RealTimePlotWidget::setRange(double xMin, double xMax, double yMin, double yMax) {
    m_plot->xAxis->setRange(xMin, xMax);
    m_plot->yAxis->setRange(yMin, yMax);
    m_plot->replot();
}

void RealTimePlotWidget::setAutoScale(bool enabled) {
    m_autoScale = enabled;
    if (enabled) {
        autoScaleAxes();
        m_plot->replot();
    }
}

void RealTimePlotWidget::setGridEnabled(bool enabled) {
    m_plot->xAxis->grid()->setVisible(enabled);
    m_plot->yAxis->grid()->setVisible(enabled);
    m_plot->replot();
}

void RealTimePlotWidget::setStreamingEnabled(bool enabled) {
    m_streamingEnabled = enabled;

    if (enabled) {
        m_replotTimer->start(1000 / m_updateRate);
    } else {
        m_replotTimer->stop();
    }
}

void RealTimePlotWidget::setUpdateRate(int fps) {
    m_updateRate = qBound(10, fps, 60);
    if (m_streamingEnabled) {
        m_replotTimer->setInterval(1000 / m_updateRate);
    }
}

void RealTimePlotWidget::setBufferSize(int size) {
    m_bufferSize = qBound(100, size, 100000);
}

void RealTimePlotWidget::setTheme(const QString& theme) {
    if (theme == "dark") {
        setupDarkTheme();
    } else if (theme == "light") {
        setupLightTheme();
    } else {
        setupProfessionalTheme();
    }
    m_plot->replot();
}

QImage RealTimePlotWidget::toImage(int width, int height) {
    return m_plot->toPixmap(width, height).toImage();
}

void RealTimePlotWidget::exportToFile(const QString& filePath, int width, int height) {
    m_plot->toPixmap(width, height).save(filePath);
}

void RealTimePlotWidget::onReplotTimeout() {
    if (m_autoScale) {
        autoScaleAxes();
    }
    m_plot->replot();
}

void RealTimePlotWidget::onMouseMove(QMouseEvent* event) {
    double x = m_plot->xAxis->pixelToCoord(event->pos().x());
    double y = m_plot->yAxis->pixelToCoord(event->pos().y());

    // Create cursor lines if not exists
    if (!m_cursorH) {
        m_cursorH = new QCPItemStraightLine(m_plot);
        m_cursorV = new QCPItemStraightLine(m_plot);
        m_cursorLabel = new QCPItemText(m_plot);
        m_cursorH->setPen(QPen(QColor(255, 255, 255, 100), 1, Qt::DashLine));
        m_cursorV->setPen(QPen(QColor(255, 255, 255, 100), 1, Qt::DashLine));
        m_cursorLabel->setColor(QColor(255, 255, 255));
        m_cursorLabel->setFont(QFont("Segoe UI", 8));
        m_cursorLabel->setBrush(QBrush(QColor(0, 0, 0, 150)));
        m_cursorLabel->setPadding(QMargins(3, 3, 3, 3));
    }

    m_cursorH->point1->setCoords(m_plot->xAxis->range().lower, y);
    m_cursorH->point2->setCoords(m_plot->xAxis->range().upper, y);
    m_cursorV->point1->setCoords(x, m_plot->yAxis->range().lower);
    m_cursorV->point2->setCoords(x, m_plot->yAxis->range().upper);

    // Format cursor label based on plot type
    QString label;
    if (m_plotType == Magnitude) {
        label = QString("F: %1 MHz\nA: %2 dB").arg(x / 1e6, 0, 'f', 3).arg(y, 0, 'f', 2);
    } else if (m_plotType == Phase) {
        label = QString("F: %1 MHz\nΦ: %2°").arg(x / 1e6, 0, 'f', 3).arg(y, 0, 'f', 1);
    } else {
        label = QString("X: %1\nY: %2").arg(x, 0, 'g', 4).arg(y, 0, 'g', 4);
    }

    m_cursorLabel->position->setCoords(x, y);
    m_cursorLabel->setText(label);

    m_plot->replot();
    emit cursorMoved(x, y);
}

void RealTimePlotWidget::autoScaleAxes() {
    double xMin = std::numeric_limits<double>::max();
    double xMax = std::numeric_limits<double>::lowest();
    double yMin = std::numeric_limits<double>::max();
    double yMax = std::numeric_limits<double>::lowest();

    for (auto it = m_traces.begin(); it != m_traces.end(); ++it) {
        if (!it.value()->visible()) continue;

        const auto& keys = m_dataKeys[it.key()];
        const auto& values = m_dataValues[it.key()];

        if (!keys.isEmpty()) {
            xMin = qMin(xMin, *std::min_element(keys.begin(), keys.end()));
            xMax = qMax(xMax, *std::max_element(keys.begin(), keys.end()));
        }
        if (!values.isEmpty()) {
            yMin = qMin(yMin, *std::min_element(values.begin(), values.end()));
            yMax = qMax(yMax, *std::max_element(values.begin(), values.end()));
        }
    }

    if (xMin < xMax && yMin < yMax) {
        double xPadding = (xMax - xMin) * 0.05;
        double yPadding = (yMax - yMin) * 0.1;

        m_plot->xAxis->setRange(xMin - xPadding, xMax + xPadding);
        m_plot->yAxis->setRange(yMin - yPadding, yMax + yPadding);
    }
}

void RealTimePlotWidget::detectPeaks(int traceId) {
    if (!m_traces.contains(traceId)) return;

    clearMarkers();

    const auto& values = m_dataValues[traceId];
    const auto& keys = m_dataKeys[traceId];

    if (values.size() < 3) return;

    // Simple peak detection
    for (int i = 1; i < values.size() - 1; ++i) {
        if (values[i] > values[i-1] && values[i] > values[i+1]) {
            // Local maximum
            PeakMarker marker;
            marker.x = keys[i];
            marker.y = values[i];
            marker.label = QString("%1 dB").arg(values[i], 0, 'f', 1);
            marker.traceId = traceId;

            // Only add significant peaks (top 5)
            bool isSignificant = true;
            for (const auto& m : m_markers) {
                if (m.y > values[i]) isSignificant = false;
            }

            if (isSignificant && m_markers.size() < 5) {
                addPeakMarker(marker);
                emit peakDetected(traceId, keys[i], values[i]);
            }
        }
    }
}

void RealTimePlotWidget::updatePlot() {
    m_plot->replot();
}

} // namespace NI
