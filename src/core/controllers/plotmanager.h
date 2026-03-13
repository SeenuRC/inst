#ifndef PLOTMANAGER_H
#define PLOTMANAGER_H

#include <QObject>
#include <QPixmap>
#include "../models/measurementdata.h"

namespace NI {

class PlotManager : public QObject {
    Q_OBJECT

public:
    explicit PlotManager(QObject* parent = nullptr);
    ~PlotManager();

    enum class PlotType {
        Magnitude,
        Phase,
        SmithChart,
        MultiTrace
    };

    void setMeasurementData(const MeasurementData& data);
    MeasurementData measurementData() const { return m_data; }

    QPixmap generatePlot(PlotType type, int width = 800, int height = 600);
    void clearPlot();

signals:
    void plotChanged();

private:
    MeasurementData m_data;
    void drawMagnitudePlot(QPainter& painter, const QRect& rect);
    void drawSmithChart(QPainter& painter, const QRect& rect);
    void drawPhasePlot(QPainter& painter, const QRect& rect);
    static QString formatFrequency(double hz);
};

} // namespace NI

#endif // PLOTMANAGER_H
