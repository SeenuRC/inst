#ifndef MEASUREMENTPAGE_H
#define MEASUREMENTPAGE_H

#include <QWizardPage>
#include <QPushButton>
#include <QProgressBar>
#include <QLabel>
#include <QVBoxLayout>
#include <QTimer>
#include "../plots/magnitudeplotwidget.h"
#include "../../core/models/measurementdata.h"

namespace NI {

class MeasurementPage : public QWizardPage {
    Q_OBJECT

public:
    explicit MeasurementPage(QWidget* parent = nullptr);

    void initializePage() override;
    void cleanupPage() override;
    int nextId() const override { return 6; }

private slots:
    void onStartClicked();
    void onStopClicked();
    void onAbortClicked();
    void updateProgress();

private:
    void setupUi();
    MeasurementData createMockData();

    QPushButton* m_startButton;
    QPushButton* m_stopButton;
    QPushButton* m_abortButton;
    QProgressBar* m_progressBar;
    QLabel* m_statusLabel;
    MagnitudePlotWidget* m_plotWidget;

    QTimer* m_timer;
    int m_progress = 0;
    bool m_sweepRunning = false;
    MeasurementData m_currentData;
};

} // namespace NI

#endif // MEASUREMENTPAGE_H
