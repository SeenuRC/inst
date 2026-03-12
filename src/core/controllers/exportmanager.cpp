#include "exportmanager.h"
#include <QFile>
#include <QTextStream>
#include <QPixmap>
#include <QPainter>
#include <QDateTime>

namespace NI {

ExportManager::ExportManager(QObject* parent)
    : QObject(parent) {
}

ExportManager::~ExportManager() {
}

bool ExportManager::exportToCsv(const MeasurementData& data, const QString& filePath,
                                bool includeMetadata) {
    QFile file(filePath);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        m_lastError = QString("Failed to open file: %1").arg(filePath);
        emit exportFailed(m_lastError);
        return false;
    }

    QTextStream out(&file);

    if (includeMetadata) {
        out << "# Measurement Data Export\n";
        out << "# Date: " << QDateTime::currentDateTime().toString() << "\n";
        out << "# Instrument: " << data.instrumentId << "\n";
        out << "# Type: " << data.measurementType << "\n";
        out << "# Points: " << data.pointCount() << "\n";
        out << "\n";
    }

    if (!data.phase.isEmpty()) {
        out << "Frequency (Hz),Magnitude (dB),Phase (deg)\n";

        for (int i = 0; i < data.pointCount(); ++i) {
            out << data.frequencyHz[i] << ","
                << data.magnitude[i] << ","
                << data.phase[i] << "\n";
        }
    } else {
        out << "Frequency (Hz),Magnitude (dB)\n";

        for (int i = 0; i < data.pointCount(); ++i) {
            out << data.frequencyHz[i] << "," << data.magnitude[i] << "\n";
        }
    }

    file.close();
    emit exportComplete(filePath);
    return true;
}

bool ExportManager::exportToImage(const MeasurementData& data, const QString& filePath,
                                  const QString& format, int width, int height) {
    QPixmap pixmap(width, height);
    pixmap.fill(Qt::white);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    QRect plotRect(80, 60, width - 120, height - 120);

    if (data.frequencyHz.isEmpty() || data.magnitude.isEmpty()) {
        painter.drawText(plotRect, Qt::AlignCenter, "No data available");
    } else {
        double xMin = *std::min_element(data.frequencyHz.begin(), data.frequencyHz.end());
        double xMax = *std::max_element(data.frequencyHz.begin(), data.frequencyHz.end());
        double yMin = *std::min_element(data.magnitude.begin(), data.magnitude.end());
        double yMax = *std::max_element(data.magnitude.begin(), data.magnitude.end());

        yMin -= 5;
        yMax += 5;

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

        QPainterPath path;
        for (int i = 0; i < data.frequencyHz.size(); ++i) {
            double x = plotRect.left() + ((data.frequencyHz[i] - xMin) / (xMax - xMin)) * plotRect.width();
            double y = plotRect.bottom() - ((data.magnitude[i] - yMin) / (yMax - yMin)) * plotRect.height();

            if (i == 0) {
                path.moveTo(x, y);
            } else {
                path.lineTo(x, y);
            }
        }

        painter.setPen(QPen(QColor(0, 100, 200), 2));
        painter.drawPath(path);

        painter.setPen(Qt::black);
        painter.drawText(plotRect.left() - 40, plotRect.top() + 10, QString::number(yMax, 'f', 1) + " dB");
        painter.drawText(plotRect.left() - 40, plotRect.bottom(), QString::number(yMin, 'f', 1) + " dB");

        QString startFreq = formatFrequency(xMin);
        QString stopFreq = formatFrequency(xMax);
        painter.drawText(plotRect.left(), plotRect.bottom() + 25, startFreq);
        painter.drawText(plotRect.right() - 60, plotRect.bottom() + 25, stopFreq);
    }

    QString title = data.measurementType;
    if (!data.instrumentId.isEmpty()) {
        title += " - " + data.instrumentId;
    }
    painter.drawText(0, 25, width, 30, Qt::AlignCenter, title);

    if (!pixmap.save(filePath, format.toUtf8().constData())) {
        m_lastError = QString("Failed to save image: %1").arg(filePath);
        emit exportFailed(m_lastError);
        return false;
    }

    emit exportComplete(filePath);
    return true;
}

QString ExportManager::formatFrequency(double hz) {
    if (hz >= 1e9) {
        return QString("%1 GHz").arg(hz / 1e9, 0, 'f', 3);
    } else if (hz >= 1e6) {
        return QString("%1 MHz").arg(hz / 1e6, 0, 'f', 3);
    }
    return QString("%1 kHz").arg(hz / 1e3, 0, 'f', 1);
}

} // namespace NI
