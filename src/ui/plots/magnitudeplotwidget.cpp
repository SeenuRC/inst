#include "magnitudeplotwidget.h"
#include <QDateTime>

namespace NI {

MagnitudePlotWidget::MagnitudePlotWidget(QWidget* parent)
    : QWidget(parent), m_plot(new QCustomPlot(this)), m_graph(nullptr) {

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(m_plot);
    layout->setContentsMargins(0, 0, 0, 0);

    setupPlot();
}

void MagnitudePlotWidget::setupPlot() {
    m_plot->setBackground(QBrush(QColor(240, 240, 240)));
    m_graph = m_plot->addGraph();
    m_graph->setPen(QPen(QColor(0, 100, 200), 2));
    m_graph->setLineStyle(1);

    m_plot->xAxis()->setLabel("Frequency (Hz)");
    m_plot->yAxis()->setLabel("Amplitude (dB)");
    m_plot->xAxis()->setBasePen(QPen(Qt::black));
    m_plot->yAxis()->setBasePen(QPen(Qt::black));
    m_plot->xAxis()->setTickPen(QPen(Qt::black));
    m_plot->yAxis()->setTickPen(QPen(Qt::black));

    m_plot->xAxisGrid()->setVisible(true);
    m_plot->yAxisGrid()->setVisible(true);

    m_plot->setInteractions(1 | 2);
}

void MagnitudePlotWidget::setData(const MeasurementData& data) {
    if (data.frequencyHz.isEmpty() || data.magnitude.isEmpty()) {
        return;
    }

    m_graph->setData(data.frequencyHz, data.magnitude);

    double xMin = *std::min_element(data.frequencyHz.begin(), data.frequencyHz.end());
    double xMax = *std::max_element(data.frequencyHz.begin(), data.frequencyHz.end());
    double yMin = *std::min_element(data.magnitude.begin(), data.magnitude.end());
    double yMax = *std::max_element(data.magnitude.begin(), data.magnitude.end());

    m_plot->xAxis()->setRange(xMin, xMax);
    m_plot->yAxis()->setRange(yMin - 5, yMax + 5);

    m_plot->replot();
}

void MagnitudePlotWidget::setTitle(const QString& title) {
    m_title = title;
    m_plot->setWindowTitle(title);
}

void MagnitudePlotWidget::setAxesLabels(const QString& xLabel, const QString& yLabel) {
    m_plot->xAxis()->setLabel(xLabel);
    m_plot->yAxis()->setLabel(yLabel);
}

void MagnitudePlotWidget::clearPlot() {
    m_graph->setData(QVector<double>(), QVector<double>());
    m_plot->replot();
}

QImage MagnitudePlotWidget::toImage(int width, int height) {
    return m_plot->toPixmap(width, height).toImage();
}

} // namespace NI
