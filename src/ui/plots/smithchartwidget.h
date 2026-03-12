#ifndef SMITHCHARTWIDGET_H
#define SMITHCHARTWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QPaintEvent>
#include <QVector>
#include "../../core/models/measurementdata.h"

namespace NI {

class SmithChartWidget : public QWidget {
    Q_OBJECT

public:
    explicit SmithChartWidget(QWidget* parent = nullptr);

    void setData(const QVector<double>& real, const QVector<double>& imag);
    void clearChart();

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void drawSmithChart(QPainter& painter);
    void drawImpedanceCircles(QPainter& painter);
    void drawDataPoints(QPainter& painter);

    QVector<double> m_real;
    QVector<double> m_imag;
};

} // namespace NI

#endif // SMITHCHARTWIDGET_H
