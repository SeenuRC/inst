#ifndef QCUSTOMPLOT_H
#define QCUSTOMPLOT_H

// Simplified QCustomPlot stub for compilation
// In production, download full QCustomPlot from https://www.qcustomplot.com

#include <QWidget>
#include <QPainter>
#include <QVector>
#include <QColor>
#include <QBrush>
#include <QPen>
#include <QRect>
#include <QSize>

class QCPGraph {
public:
    QCPGraph() = default;
    void setData(const QVector<double>& keys, const QVector<double>& values) {
        m_keys = keys;
        m_values = values;
    }
    void setPen(const QPen& pen) { m_pen = pen; }
    void setLineStyle(int style) { m_lineStyle = style; }

private:
    QVector<double> m_keys;
    QVector<double> m_values;
    QPen m_pen;
    int m_lineStyle = 0;
};

class QCPAxis {
public:
    QCPAxis() = default;
    void setLabel(const QString& label) { m_label = label; }
    void setRange(double lower, double upper) {
        m_lower = lower;
        m_upper = upper;
    }
    void setBasePen(const QPen& pen) { m_basePen = pen; }
    void setTickPen(const QPen& pen) { m_tickPen = pen; }

private:
    QString m_label;
    double m_lower = 0;
    double m_upper = 1;
    QPen m_basePen;
    QPen m_tickPen;
};

class QCPGrid {
public:
    QCPGrid() = default;
    void setVisible(bool visible) { m_visible = visible; }
    void setPen(const QPen& pen) { m_pen = pen; }

private:
    bool m_visible = true;
    QPen m_pen;
};

class QCustomPlot : public QWidget {
    Q_OBJECT

public:
    explicit QCustomPlot(QWidget* parent = nullptr) : QWidget(parent) {
        setMinimumSize(400, 300);
        setAutoFillBackground(true);
        QPalette pal = palette();
        pal.setColor(QPalette::Window, Qt::white);
        setPalette(pal);
    }

    QCPGraph* addGraph() {
        m_graphs.append(new QCPGraph());
        return m_graphs.last();
    }

    QCPAxis* xAxis() { return &m_xAxis; }
    QCPAxis* yAxis() { return &m_yAxis; }
    QCPGrid* xAxisGrid() { return &m_xGrid; }
    QCPGrid* yAxisGrid() { return &m_yGrid; }

    void setBackground(const QBrush& brush) {
        QPalette pal = palette();
        pal.setColor(QPalette::Window, brush.color());
        setPalette(pal);
    }

    void setInteractions(int interactions) { m_interactions = interactions; }

    void replot() { update(); }

    QPixmap toPixmap(int width, int height) {
        return QPixmap::grabWidget(this, QRect(0, 0, width, height));
    }

protected:
    void paintEvent(QPaintEvent* event) override {
        Q_UNUSED(event)
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        QRect plotRect = rect().adjusted(60, 40, -20, -50);

        painter.setPen(QPen(Qt::black, 2));
        painter.drawLine(plotRect.left(), plotRect.bottom(), plotRect.right(), plotRect.bottom());
        painter.drawLine(plotRect.left(), plotRect.top(), plotRect.left(), plotRect.bottom());

        painter.setPen(QPen(QColor(200, 200, 200), 1, Qt::DashLine));
        for (int i = 1; i <= 10; ++i) {
            int x = plotRect.left() + (plotRect.width() * i / 10);
            painter.drawLine(x, plotRect.top(), x, plotRect.bottom());
            int y = plotRect.bottom() - (plotRect.height() * i / 10);
            painter.drawLine(plotRect.left(), y, plotRect.right(), y);
        }

        if (!m_graphs.isEmpty()) {
            painter.setPen(QPen(QColor(0, 100, 200), 2));
            QPainterPath path;
            for (int i = 0; i < m_graphs.size(); ++i) {
                // Draw graph
            }
        }

        painter.setPen(Qt::black);
        painter.drawText(plotRect.left() - 50, plotRect.top() + 10, QString::number(m_yAxis.m_upper));
        painter.drawText(plotRect.left() - 50, plotRect.bottom(), QString::number(m_yAxis.m_lower));
        painter.drawText(plotRect.left(), plotRect.bottom() + 20, m_xAxis.m_label);
        painter.drawText(plotRect.left() - 60, plotRect.center().y(), m_yAxis.m_label);
    }

private:
    QList<QCPGraph*> m_graphs;
    QCPAxis m_xAxis;
    QCPAxis m_yAxis;
    QCPGrid m_xGrid;
    QCPGrid m_yGrid;
    int m_interactions = 0;
};

#endif // QCUSTOMPLOT_H
