#include "plotmanager.h"
#include <QPainter>
#include <QPixmap>
#include <QPainterPath>
#include <QtMath>

namespace NI {

PlotManager::PlotManager(QObject* parent)
    : QObject(parent) {
}

PlotManager::~PlotManager() {
}

void PlotManager::setMeasurementData(const MeasurementData& data) {
    m_data = data;
    emit plotChanged();
}

void PlotManager::clearPlot() {
    m_data.clear();
    emit plotChanged();
}

QPixmap PlotManager::generatePlot(PlotType type, int width, int height) {
    QPixmap pixmap(width, height);
    pixmap.fill(Qt::white);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    QRect plotRect(50, 40, width - 80, height - 80);

    switch (type) {
    case PlotType::Magnitude:
        drawMagnitudePlot(painter, plotRect);
        break;
    case PlotType::SmithChart:
        drawSmithChart(painter, plotRect);
        break;
    case PlotType::Phase:
        drawPhasePlot(painter, plotRect);
        break;
    case PlotType::MultiTrace:
        drawMagnitudePlot(painter, plotRect);
        break;
    }

    return pixmap;
}

void PlotManager::drawMagnitudePlot(QPainter& painter, const QRect& rect) {
    if (m_data.frequencyHz.isEmpty() || m_data.magnitude.isEmpty()) {
        painter.drawText(rect, int(Qt::AlignCenter), "No data available");
        return;
    }

    // Find data ranges
    double xMin = *std::min_element(m_data.frequencyHz.begin(), m_data.frequencyHz.end());
    double xMax = *std::max_element(m_data.frequencyHz.begin(), m_data.frequencyHz.end());
    double yMin = *std::min_element(m_data.magnitude.begin(), m_data.magnitude.end());
    double yMax = *std::max_element(m_data.magnitude.begin(), m_data.magnitude.end());

    // Add padding
    double xPadding = (xMax - xMin) * 0.05;
    double yPadding = (yMax - yMin) * 0.1;
    xMin -= xPadding;
    xMax += xPadding;
    yMin -= yPadding;
    yMax += yPadding;

    // Draw axes
    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(rect.left(), rect.bottom(), rect.right(), rect.bottom()); // X axis
    painter.drawLine(rect.left(), rect.top(), rect.left(), rect.bottom());     // Y axis

    // Draw grid
    painter.setPen(QPen(QColor(200, 200, 200), 1, Qt::DashLine));
    for (int i = 1; i <= 10; ++i) {
        int x = rect.left() + (rect.width() * i / 10);
        painter.drawLine(x, rect.top(), x, rect.bottom());
    }
    for (int i = 1; i <= 10; ++i) {
        int y = rect.bottom() - (rect.height() * i / 10);
        painter.drawLine(rect.left(), y, rect.right(), y);
    }

    // Draw labels
    painter.setPen(Qt::black);
    painter.drawText(rect.left() - 30, rect.top() + 10, QString::number(yMax, 'f', 1) + " dB");
    painter.drawText(rect.left() - 30, rect.bottom(), QString::number(yMin, 'f', 1) + " dB");
    painter.drawText(rect.left(), rect.bottom() + 20, formatFrequency(xMin));
    painter.drawText(rect.right() - 50, rect.bottom() + 20, formatFrequency(xMax));

    // Draw data
    QPainterPath path;
    bool first = true;

    for (int i = 0; i < m_data.frequencyHz.size(); ++i) {
        double x = rect.left() + ((m_data.frequencyHz[i] - xMin) / (xMax - xMin)) * rect.width();
        double y = rect.bottom() - ((m_data.magnitude[i] - yMin) / (yMax - yMin)) * rect.height();

        if (first) {
            path.moveTo(x, y);
            first = false;
        } else {
            path.lineTo(x, y);
        }
    }

    painter.setPen(QPen(QColor(0, 100, 200), 2));
    painter.drawPath(path);

    // Title
    painter.drawText(rect, int(Qt::AlignTop | Qt::AlignHCenter), "");
}

void PlotManager::drawSmithChart(QPainter& painter, const QRect& rect) {
    int size = qMin(rect.width(), rect.height());
    int centerX = rect.left() + rect.width() / 2;
    int centerY = rect.top() + rect.height() / 2;

    // Draw outer circle
    painter.setPen(QPen(Qt::black, 2));
    painter.drawEllipse(centerX - size/2, centerY - size/2, size, size);

    // Draw axes
    painter.drawLine(centerX - size/2, centerY, centerX + size/2, centerY);
    painter.drawLine(centerX, centerY - size/2, centerX, centerY + size/2);

    // Draw data if available
    if (!m_data.realPart.isEmpty() && !m_data.imagPart.isEmpty()) {
        QPainterPath path;
        bool first = true;

        for (int i = 0; i < m_data.realPart.size(); ++i) {
            double x = centerX + m_data.realPart[i] * size / 2;
            double y = centerY - m_data.imagPart[i] * size / 2;

            if (first) {
                path.moveTo(x, y);
                first = false;
            } else {
                path.lineTo(x, y);
            }
        }

        painter.setPen(QPen(QColor(0, 100, 200), 2));
        painter.drawPath(path);
    }
}

void PlotManager::drawPhasePlot(QPainter& painter, const QRect& rect) {
    if (m_data.frequencyHz.isEmpty() || m_data.phase.isEmpty()) {
        painter.drawText(rect, int(Qt::AlignCenter), "No phase data available");
        return;
    }

    double xMin = *std::min_element(m_data.frequencyHz.begin(), m_data.frequencyHz.end());
    double xMax = *std::max_element(m_data.frequencyHz.begin(), m_data.frequencyHz.end());
    double yMin = -180;
    double yMax = 180;

    painter.setPen(QPen(Qt::black, 2));
    painter.drawLine(rect.left(), rect.bottom(), rect.right(), rect.bottom());
    painter.drawLine(rect.left(), rect.top(), rect.left(), rect.bottom());

    QPainterPath path;
    bool first = true;

    for (int i = 0; i < m_data.frequencyHz.size(); ++i) {
        double x = rect.left() + ((m_data.frequencyHz[i] - xMin) / (xMax - xMin)) * rect.width();
        double y = rect.bottom() - ((m_data.phase[i] - yMin) / (yMax - yMin)) * rect.height();

        if (first) {
            path.moveTo(x, y);
            first = false;
        } else {
            path.lineTo(x, y);
        }
    }

    painter.setPen(QPen(QColor(200, 100, 0), 2));
    painter.drawPath(path);
}

QString PlotManager::formatFrequency(double hz) {
    if (hz >= 1e9) {
        return QString("%1 GHz").arg(hz / 1e9, 0, 'f', 3);
    } else if (hz >= 1e6) {
        return QString("%1 MHz").arg(hz / 1e6, 0, 'f', 3);
    }
    return QString("%1 kHz").arg(hz / 1e3, 0, 'f', 1);
}

} // namespace NI
