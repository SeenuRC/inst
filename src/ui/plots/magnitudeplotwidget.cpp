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
    // Dark themed plot background
    m_plot->setBackground(QBrush(QColor(30, 30, 46)));

    m_graph = m_plot->addGraph();
    m_graph->setPen(QPen(QColor(0, 212, 255), 2));  // Cyan trace
    m_graph->setLineStyle(QCPGraph::lsLine);

    // X Axis styling
    m_plot->xAxis->setLabel("Frequency (Hz)");
    m_plot->xAxis->setBasePen(QPen(QColor(180, 180, 200)));
    m_plot->xAxis->setTickPen(QPen(QColor(180, 180, 200)));
    m_plot->xAxis->setSubTickPen(QPen(QColor(100, 100, 120)));
    m_plot->xAxis->setLabelColor(QColor(200, 200, 220));
    m_plot->xAxis->setTickLabelColor(QColor(180, 180, 200));

    // Y Axis styling
    m_plot->yAxis->setLabel("Amplitude (dB)");
    m_plot->yAxis->setBasePen(QPen(QColor(180, 180, 200)));
    m_plot->yAxis->setTickPen(QPen(QColor(180, 180, 200)));
    m_plot->yAxis->setSubTickPen(QPen(QColor(100, 100, 120)));
    m_plot->yAxis->setLabelColor(QColor(200, 200, 220));
    m_plot->yAxis->setTickLabelColor(QColor(180, 180, 200));

    // Grid styling
    m_plot->xAxis->grid()->setVisible(true);
    m_plot->xAxis->grid()->setPen(QPen(QColor(60, 60, 80), 1, Qt::DotLine));
    m_plot->yAxis->grid()->setVisible(true);
    m_plot->yAxis->grid()->setPen(QPen(QColor(60, 60, 80), 1, Qt::DotLine));

    // Enable zoom and drag interactions
    m_plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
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

    m_plot->xAxis->setRange(xMin, xMax);
    m_plot->yAxis->setRange(yMin - 5, yMax + 5);

    m_plot->replot();
}

void MagnitudePlotWidget::setTitle(const QString& title) {
    m_title = title;
    // Use a QCPTextElement for the plot title
    if (m_plot->plotLayout()->rowCount() == 1) {
        m_plot->plotLayout()->insertRow(0);
    }
    QCPTextElement* titleElem = new QCPTextElement(m_plot, title,
                                                    QFont("Segoe UI", 12, QFont::Bold));
    titleElem->setTextColor(QColor(200, 200, 220));
    m_plot->plotLayout()->addElement(0, 0, titleElem);
    m_plot->replot();
}

void MagnitudePlotWidget::setAxesLabels(const QString& xLabel, const QString& yLabel) {
    m_plot->xAxis->setLabel(xLabel);
    m_plot->yAxis->setLabel(yLabel);
}

void MagnitudePlotWidget::clearPlot() {
    m_graph->setData(QVector<double>(), QVector<double>());
    m_plot->replot();
}

QImage MagnitudePlotWidget::toImage(int width, int height) {
    return m_plot->toPixmap(width, height).toImage();
}

} // namespace NI
