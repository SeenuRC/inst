#ifndef MAGNITUDEPLOTWIDGET_H
#define MAGNITUDEPLOTWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include "qcustomplot.h"
#include "../../core/models/measurementdata.h"

namespace NI {

class MagnitudePlotWidget : public QWidget {
    Q_OBJECT

public:
    explicit MagnitudePlotWidget(QWidget* parent = nullptr);

    void setData(const MeasurementData& data);
    void setTitle(const QString& title);
    void setAxesLabels(const QString& xLabel, const QString& yLabel);
    void clearPlot();

    QImage toImage(int width = 800, int height = 600);

private:
    void setupPlot();

    QCustomPlot* m_plot;
    QCPGraph* m_graph;
    QString m_title;
};

} // namespace NI

#endif // MAGNITUDEPLOTWIDGET_H
