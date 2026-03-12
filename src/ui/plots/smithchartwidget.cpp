#include "smithchartwidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

namespace NI {

SmithChartWidget::SmithChartWidget(QWidget* parent)
    : QWidget(parent) {

    setMinimumSize(400, 400);
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setPalette(pal);
}

void SmithChartWidget::setData(const QVector<double>& real, const QVector<double>& imag) {
    m_real = real;
    m_imag = imag;
    update();
}

void SmithChartWidget::clearChart() {
    m_real.clear();
    m_imag.clear();
    update();
}

void SmithChartWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    drawSmithChart(painter);

    if (!m_real.isEmpty()) {
        drawDataPoints(painter);
    }
}

void SmithChartWidget::drawSmithChart(QPainter& painter) {
    int w = width();
    int h = height();
    int size = qMin(w, h) - 40;
    int centerX = w / 2;
    int centerY = h / 2;

    painter.setPen(QPen(Qt::black, 2));
    painter.drawEllipse(centerX - size/2, centerY - size/2, size, size);

    painter.drawLine(centerX - size/2, centerY, centerX + size/2, centerY);
    painter.drawLine(centerX, centerY - size/2, centerX, centerY + size/2);

    drawImpedanceCircles(painter);
}

void SmithChartWidget::drawImpedanceCircles(QPainter& painter) {
    int w = width();
    int h = height();
    int size = qMin(w, h) - 40;
    int centerX = w / 2;
    int centerY = h / 2;
    double radius = size / 2.0;

    painter.setPen(QPen(QColor(150, 150, 150), 1, Qt::DashLine));

    for (double r : {0.2, 0.5, 1.0, 2.0, 5.0}) {
        double circleRadius = radius / (r + 1);
        double circleCenterX = centerX + (radius * r / (r + 1));
        painter.drawEllipse(QPointF(circleCenterX, centerY),
                           circleRadius, circleRadius);
    }
}

void SmithChartWidget::drawDataPoints(QPainter& painter) {
    if (m_real.isEmpty() || m_imag.isEmpty()) {
        return;
    }

    int w = width();
    int h = height();
    int size = qMin(w, h) - 40;
    int centerX = w / 2;
    int centerY = h / 2;
    double radius = size / 2.0;

    painter.setPen(QPen(QColor(0, 100, 200), 2));
    painter.setBrush(QBrush(QColor(0, 100, 200, 100)));

    QPainterPath path;
    bool first = true;

    for (int i = 0; i < m_real.size(); ++i) {
        double x = centerX + m_real[i] * radius;
        double y = centerY - m_imag[i] * radius;

        if (first) {
            path.moveTo(x, y);
            first = false;
        } else {
            path.lineTo(x, y);
        }

        painter.drawEllipse(QPointF(x, y), 3, 3);
    }

    painter.drawPath(path);
}

} // namespace NI
