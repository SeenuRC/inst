#include "measurementpage.h"
#include <QGroupBox>
#include <QGridLayout>
#include <QMessageBox>
#include <qrand.h>

namespace NI {

MeasurementPage::MeasurementPage(QWidget* parent)
    : QWizardPage(parent), m_timer(new QTimer(this)) {

    setTitle("Step 6: Measurement");
    setSubTitle("Start the sweep and view real-time results.");

    setupUi();

    connect(m_timer, &QTimer::timeout, this, &MeasurementPage::updateProgress);
}

void MeasurementPage::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);

    auto* controlGroup = new QGroupBox("Sweep Control");
    auto* controlLayout = new QHBoxLayout();

    m_startButton = new QPushButton("Start Sweep");
    m_stopButton = new QPushButton("Stop");
    m_abortButton = new QPushButton("Abort");

    connect(m_startButton, &QPushButton::clicked, this, &MeasurementPage::onStartClicked);
    connect(m_stopButton, &QPushButton::clicked, this, &MeasurementPage::onStopClicked);
    connect(m_abortButton, &QPushButton::clicked, this, &MeasurementPage::onAbortClicked);

    m_stopButton->setEnabled(false);
    m_abortButton->setEnabled(false);

    controlLayout->addWidget(m_startButton);
    controlLayout->addWidget(m_stopButton);
    controlLayout->addWidget(m_abortButton);
    controlLayout->addStretch();

    controlGroup->setLayout(controlLayout);
    mainLayout->addWidget(controlGroup);

    auto* progressGroup = new QGroupBox("Progress");
    auto* progressLayout = new QVBoxLayout();

    m_progressBar = new QProgressBar();
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);

    m_statusLabel = new QLabel("Ready to start measurement");

    progressLayout->addWidget(m_progressBar);
    progressLayout->addWidget(m_statusLabel);

    progressGroup->setLayout(progressLayout);
    mainLayout->addWidget(progressGroup);

    auto* plotGroup = new QGroupBox("Live Measurement Display");
    auto* plotLayout = new QVBoxLayout();

    m_plotWidget = new MagnitudePlotWidget();

    plotLayout->addWidget(m_plotWidget);
    plotGroup->setLayout(plotLayout);
    mainLayout->addWidget(plotGroup, 1);
}

void MeasurementPage::initializePage() {
    m_progress = 0;
    m_sweepRunning = false;
    m_progressBar->setValue(0);
    m_statusLabel->setText("Ready to start measurement");
    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    m_abortButton->setEnabled(false);

    double startFreq = field("startFreqGHz").toDouble();
    double stopFreq = field("stopFreqGHz").toDouble();
    m_plotWidget->setTitle(QString("Frequency Sweep: %.3f - %.3f GHz").arg(startFreq).arg(stopFreq));
}

void MeasurementPage::cleanupPage() {
    if (m_timer->isActive()) {
        m_timer->stop();
    }
    m_sweepRunning = false;
}

void MeasurementPage::onStartClicked() {
    m_sweepRunning = true;
    m_progress = 0;

    m_startButton->setEnabled(false);
    m_stopButton->setEnabled(true);
    m_abortButton->setEnabled(true);

    m_statusLabel->setText("Sweep in progress...");
    m_timer->start(100);
}

void MeasurementPage::onStopClicked() {
    if (m_timer->isActive()) {
        m_timer->stop();
    }

    m_sweepRunning = false;
    m_statusLabel->setText("Sweep stopped by user");

    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    m_abortButton->setEnabled(false);
}

void MeasurementPage::onAbortClicked() {
    if (m_timer->isActive()) {
        m_timer->stop();
    }

    m_sweepRunning = false;
    m_plotWidget->clearPlot();

    m_statusLabel->setText("Sweep aborted");
    m_progressBar->setValue(0);

    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    m_abortButton->setEnabled(false);
}

void MeasurementPage::updateProgress() {
    if (!m_sweepRunning) return;

    m_progress += 2;
    m_progressBar->setValue(m_progress);

    if (m_currentData.frequencyHz.isEmpty()) {
        m_currentData = createMockData();
    }

    int displayPoints = m_currentData.pointCount() * m_progress / 100;
    MeasurementData partialData;
    partialData.frequencyHz = m_currentData.frequencyHz.mid(0, displayPoints);
    partialData.magnitude = m_currentData.magnitude.mid(0, displayPoints);
    m_plotWidget->setData(partialData);

    if (m_progress >= 100) {
        m_timer->stop();
        m_sweepRunning = false;

        m_statusLabel->setText("Sweep complete!");
        m_startButton->setEnabled(true);
        m_stopButton->setEnabled(false);
        m_abortButton->setEnabled(false);

        wizard()->setProperty("measurementData", QVariant::fromValue(m_currentData));
    }
}

MeasurementData MeasurementPage::createMockData() {
    MeasurementData data;

    double startFreq = field("startFreqGHz").toDouble() * 1e9;
    double stopFreq = field("stopFreqGHz").toDouble() * 1e9;
    int numPoints = field("numPoints").toInt();

    data.frequencyHz.reserve(numPoints);
    data.magnitude.reserve(numPoints);

    double step = (stopFreq - startFreq) / qMax(1, numPoints - 1);

    for (int i = 0; i < numPoints; ++i) {
        double freq = startFreq + (i * step);
        data.frequencyHz.append(freq);

        double mag = -30.0 + 10.0 * qSin((i * 3.14159) / (numPoints / 2))
                     + (qrand() % 100) / 50.0;
        data.magnitude.append(mag);
    }

    data.timestamp = QDateTime::currentDateTime();
    data.instrumentId = "MOCK_INSTRUMENT";
    data.measurementType = "SA_MAGNITUDE";

    return data;
}

} // namespace NI
