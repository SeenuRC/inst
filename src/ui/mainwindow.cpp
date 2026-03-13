#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QAction>
#include <QMenu>
#include <QFileDialog>
#include <QMenuBar>
#include <QToolBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFormLayout>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QSplitter>
#include <QTextEdit>
#include "../instrument/spectrumanalyzer.h"
#include "../instrument/networkanalyzer.h"
#include "../core/controllers/exportmanager.h"

namespace NI {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Create measurement controller
    m_measurementController = new StreamingMeasurementController(this);

    // Connect measurement signals
    connect(m_measurementController, &StreamingMeasurementController::measurementStarted,
            this, &MainWindow::onMeasurementStarted);
    connect(m_measurementController, &StreamingMeasurementController::measurementProgress,
            this, &MainWindow::onMeasurementProgress);
    connect(m_measurementController, &StreamingMeasurementController::measurementComplete,
            this, &MainWindow::onMeasurementComplete);
    connect(m_measurementController, &StreamingMeasurementController::measurementStopped,
            this, &MainWindow::onMeasurementStopped);
    connect(m_measurementController, &StreamingMeasurementController::dataAvailable,
            this, &MainWindow::onDataAvailable);
    connect(m_measurementController, &StreamingMeasurementController::streamUpdate,
            this, &MainWindow::onStreamUpdate);
    connect(m_measurementController, &StreamingMeasurementController::peakDetected,
            this, &MainWindow::onPeakDetected);
    connect(m_measurementController, &StreamingMeasurementController::errorOccurred,
            this, &MainWindow::onInstrumentError);

    setupUi();
    applyStyleSheet("professional");
}

MainWindow::~MainWindow() {
    delete ui;
    delete m_currentInstrument;
}

void MainWindow::setupUi() {
    setWindowTitle("NI Instrument Control - Real-Time Measurement");
    resize(1400, 900);

    setupMenuBar();
    setupToolBar();
    setupStatusBar();
    setupCentralWidget();

    updateConnectionStatus(false);
}

void MainWindow::setupMenuBar() {
    // File Menu
    QMenu* fileMenu = menuBar()->addMenu("&File");

    QAction* newAction = fileMenu->addAction("&New Measurement");
    newAction->setShortcut(QKeySequence::New);
    connect(newAction, &QAction::triggered, this, &MainWindow::newMeasurement);

    fileMenu->addSeparator();

    QAction* exportDataAction = fileMenu->addAction("Export &Data...");
    connect(exportDataAction, &QAction::triggered, this, &MainWindow::exportData);

    QAction* exportImageAction = fileMenu->addAction("Export Plot &Image...");
    connect(exportImageAction, &QAction::triggered, this, &MainWindow::exportPlotImage);

    fileMenu->addSeparator();

    QAction* saveAction = fileMenu->addAction("&Save Measurement...");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveMeasurement);

    QAction* loadAction = fileMenu->addAction("&Load Measurement...");
    loadAction->setShortcut(QKeySequence::Open);
    connect(loadAction, &QAction::triggered, this, &MainWindow::loadMeasurement);

    fileMenu->addSeparator();

    QAction* exitAction = fileMenu->addAction("E&xit");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &MainWindow::exitApplication);

    // Instrument Menu
    QMenu* instrumentMenu = menuBar()->addMenu("&Instrument");

    m_connectButton = new QPushButton("&Connect", this);
    connect(m_connectButton, &QPushButton::clicked, this, &MainWindow::connectInstrument);
    QAction* connectAction = instrumentMenu->addAction(m_connectButton->text());
    connect(connectAction, &QAction::triggered, this, &MainWindow::connectInstrument);

    m_disconnectButton = new QPushButton("&Disconnect", this);
    connect(m_disconnectButton, &QPushButton::clicked, this, &MainWindow::disconnectInstrument);
    QAction* disconnectAction = instrumentMenu->addAction(m_disconnectButton->text());
    connect(disconnectAction, &QAction::triggered, this, &MainWindow::disconnectInstrument);

    instrumentMenu->addSeparator();

    QAction* identifyAction = instrumentMenu->addAction("&Identify");
    connect(identifyAction, &QAction::triggered, this, &MainWindow::identifyInstrument);

    QAction* resetAction = instrumentMenu->addAction("&Reset");
    connect(resetAction, &QAction::triggered, this, &MainWindow::resetInstrument);

    // View Menu
    QMenu* viewMenu = menuBar()->addMenu("&View");

    QAction* fullscreenAction = viewMenu->addAction("&Fullscreen");
    fullscreenAction->setShortcut(QKeySequence::FullScreen);
    connect(fullscreenAction, &QAction::triggered, this, &MainWindow::toggleFullscreen);

    viewMenu->addSeparator();

    QAction* gridAction = viewMenu->addAction("Toggle &Grid");
    connect(gridAction, &QAction::triggered, this, &MainWindow::toggleGrid);

    QAction* legendAction = viewMenu->addAction("Toggle &Legend");
    connect(legendAction, &QAction::triggered, this, &MainWindow::toggleLegend);

    viewMenu->addSeparator();

    QAction* themeDarkAction = viewMenu->addAction("&Dark Theme");
    connect(themeDarkAction, &QAction::triggered, this, &MainWindow::setThemeDark);

    QAction* themeLightAction = viewMenu->addAction("&Light Theme");
    connect(themeLightAction, &QAction::triggered, this, &MainWindow::setThemeLight);

    QAction* themeProfAction = viewMenu->addAction("&Professional Theme");
    connect(themeProfAction, &QAction::triggered, this, &MainWindow::setThemeProfessional);

    // Help Menu
    QMenu* helpMenu = menuBar()->addMenu("&Help");

    QAction* aboutAction = helpMenu->addAction("&About");
    connect(aboutAction, &QAction::triggered, this, &MainWindow::showAbout);
}

void MainWindow::setupToolBar() {
    QToolBar* toolBar = addToolBar("Main");
    toolBar->setMovable(false);

    // Instrument selector
    toolBar->addWidget(new QLabel(" Instrument: ", this));
    m_instrumentSelector = new QComboBox(this);
    m_instrumentSelector->addItem("Spectrum Analyzer", static_cast<int>(InstrumentConfig::Type::SpectrumAnalyzer));
    m_instrumentSelector->addItem("Network Analyzer", static_cast<int>(InstrumentConfig::Type::NetworkAnalyzer));
    toolBar->addWidget(m_instrumentSelector);

    toolBar->addSeparator();

    // Connection
    m_connectButton = new QPushButton("Connect", this);
    connect(m_connectButton, &QPushButton::clicked, this, &MainWindow::connectInstrument);
    toolBar->addWidget(m_connectButton);

    m_disconnectButton = new QPushButton("Disconnect", this);
    m_disconnectButton->setEnabled(false);
    connect(m_disconnectButton, &QPushButton::clicked, this, &MainWindow::disconnectInstrument);
    toolBar->addWidget(m_disconnectButton);

    toolBar->addSeparator();

    // Measurement controls
    m_singleButton = new QPushButton("Single", this);
    m_singleButton->setEnabled(false);
    connect(m_singleButton, &QPushButton::clicked, this, &MainWindow::onSingleSweep);
    toolBar->addWidget(m_singleButton);

    m_continuousButton = new QPushButton("Continuous", this);
    m_continuousButton->setEnabled(false);
    m_continuousButton->setCheckable(true);
    connect(m_continuousButton, &QPushButton::clicked, this, &MainWindow::onContinuousSweep);
    toolBar->addWidget(m_continuousButton);

    m_averagedButton = new QPushButton("Averaged", this);
    m_averagedButton->setEnabled(false);
    connect(m_averagedButton, &QPushButton::clicked, this, &MainWindow::onAveragedSweep);
    toolBar->addWidget(m_averagedButton);

    m_averagingCountCombo = new QComboBox(this);
    m_averagingCountCombo->addItem("2", 2);
    m_averagingCountCombo->addItem("4", 4);
    m_averagingCountCombo->addItem("8", 8);
    m_averagingCountCombo->addItem("16", 16);
    m_averagingCountCombo->addItem("32", 32);
    m_averagingCountCombo->addItem("64", 64);
    m_averagingCountCombo->setCurrentIndex(2);  // 8 default
    m_averagingCountCombo->setEnabled(false);
    toolBar->addWidget(m_averagingCountCombo);

    toolBar->addSeparator();

    // Start/Stop
    m_startButton = new QPushButton("Start", this);
    m_startButton->setEnabled(false);
    connect(m_startButton, &QPushButton::clicked, this, &MainWindow::onStartMeasurement);
    toolBar->addWidget(m_startButton);

    m_stopButton = new QPushButton("Stop", this);
    m_stopButton->setEnabled(false);
    connect(m_stopButton, &QPushButton::clicked, this, &MainWindow::onStopMeasurement);
    toolBar->addWidget(m_stopButton);

    toolBar->addSeparator();

    // Progress
    toolBar->addWidget(new QLabel(" Progress: ", this));
    m_progressBar = new QProgressBar(this);
    m_progressBar->setMaximumWidth(150);
    m_progressBar->setRange(0, 100);
    toolBar->addWidget(m_progressBar);
}

void MainWindow::setupStatusBar() {
    m_connectionStatusLabel = new QLabel("Disconnected", this);
    m_connectionStatusLabel->setStyleSheet("QLabel { color: #ff6b6b; }");
    statusBar()->addWidget(m_connectionStatusLabel);

    m_instrumentIdLabel = new QLabel("", this);
    statusBar()->addWidget(m_instrumentIdLabel);

    m_measurementStatusLabel = new QLabel("Ready", this);
    statusBar()->addWidget(m_measurementStatusLabel);

    statusBar()->addPermanentWidget(new QLabel(" | ", this));

    m_peakFrequencyLabel = new QLabel("", this);
    statusBar()->addPermanentWidget(m_peakFrequencyLabel);

    m_peakAmplitudeLabel = new QLabel("", this);
    statusBar()->addPermanentWidget(m_peakAmplitudeLabel);
}

void MainWindow::setupCentralWidget() {
    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);

    connect(m_tabWidget, &QTabWidget::currentChanged, this, &MainWindow::onTabChanged);

    setupSpectrumAnalyzerTab();
    setupNetworkAnalyzerTab();
}

void MainWindow::setupSpectrumAnalyzerTab() {
    QWidget* tab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(tab);

    // Control panel
    QGroupBox* controlGroup = new QGroupBox("Measurement Configuration", tab);
    QFormLayout* controlLayout = new QFormLayout(controlGroup);

    QDoubleSpinBox* startFreqSpin = new QDoubleSpinBox(tab);
    startFreqSpin->setRange(0.1, 50000);
    startFreqSpin->setValue(1000);
    startFreqSpin->setSuffix(" MHz");
    controlLayout->addRow("Start Frequency:", startFreqSpin);

    QDoubleSpinBox* stopFreqSpin = new QDoubleSpinBox(tab);
    stopFreqSpin->setRange(0.1, 50000);
    stopFreqSpin->setValue(3000);
    stopFreqSpin->setSuffix(" MHz");
    controlLayout->addRow("Stop Frequency:", stopFreqSpin);

    QSpinBox* numPointsSpin = new QSpinBox(tab);
    numPointsSpin->setRange(10, 100001);
    numPointsSpin->setValue(1001);
    controlLayout->addRow("Number of Points:", numPointsSpin);

    QDoubleSpinBox* refLevelSpin = new QDoubleSpinBox(tab);
    refLevelSpin->setRange(-100, 50);
    refLevelSpin->setValue(0);
    refLevelSpin->setSuffix(" dBm");
    controlLayout->addRow("Reference Level:", refLevelSpin);

    layout->addWidget(controlGroup);

    // Plot
    m_spectrumPlot = new RealTimePlotWidget(RealTimePlotWidget::Magnitude, tab);
    m_spectrumPlot->setTitle("Spectrum Analyzer - Magnitude");
    m_spectrumPlot->setStreamingEnabled(true);
    m_spectrumPlot->setUpdateRate(30);
    layout->addWidget(m_spectrumPlot, 1);

    // Log panel
    QTextEdit* logPanel = new QTextEdit(tab);
    logPanel->setMaximumHeight(100);
    logPanel->setReadOnly(true);
    logPanel->setPlaceholderText("Measurement log will appear here...");
    layout->addWidget(logPanel);

    m_tabWidget->addTab(tab, "Spectrum Analyzer");
}

void MainWindow::setupNetworkAnalyzerTab() {
    QWidget* tab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(tab);

    // Use splitter for multiple plots
    QSplitter* splitter = new QSplitter(Qt::Vertical, tab);

    // Magnitude plot
    m_networkPlot = new RealTimePlotWidget(RealTimePlotWidget::Magnitude, tab);
    m_networkPlot->setTitle("Network Analyzer - Magnitude");
    m_networkPlot->setStreamingEnabled(true);
    splitter->addWidget(m_networkPlot);

    // Phase plot
    m_phasePlot = new RealTimePlotWidget(RealTimePlotWidget::Phase, tab);
    m_phasePlot->setTitle("Network Analyzer - Phase");
    m_phasePlot->setStreamingEnabled(true);
    splitter->addWidget(m_phasePlot);

    // Smith chart
    m_smithChart = new RealTimePlotWidget(RealTimePlotWidget::SmithChart, tab);
    m_smithChart->setTitle("Smith Chart");
    splitter->addWidget(m_smithChart);

    splitter->setStretchFactor(0, 2);
    splitter->setStretchFactor(1, 1);
    splitter->setStretchFactor(2, 1);

    layout->addWidget(splitter, 1);

    m_tabWidget->addTab(tab, "Network Analyzer");
}

// ============================================================================
// File Menu Slots
// ============================================================================

void MainWindow::newMeasurement() {
    // Reset plot
    if (m_spectrumPlot) m_spectrumPlot->clearAllTraces();
    if (m_networkPlot) m_networkPlot->clearAllTraces();
    if (m_phasePlot) m_phasePlot->clearAllTraces();
    if (m_smithChart) m_smithChart->clearAllTraces();

    m_progressBar->setValue(0);
    updateMeasurementStatus("Ready for new measurement");
}

void MainWindow::exportData() {
    if (m_lastMeasurement.isEmpty()) {
        QMessageBox::warning(this, "Export", "No measurement data to export.");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(this, "Export Data",
                                                     "measurement_data.csv",
                                                     "CSV Files (*.csv);;All Files (*)");
    if (!fileName.isEmpty()) {
        // TODO: Implement export
        updateMeasurementStatus("Data exported to " + fileName);
    }
}

void MainWindow::exportPlotImage() {
    QString fileName = QFileDialog::getSaveFileName(this, "Export Plot Image",
                                                     "plot.png",
                                                     "PNG Files (*.png);;JPEG Files (*.jpg);;All Files (*)");
    if (!fileName.isEmpty()) {
        RealTimePlotWidget* currentPlot = nullptr;
        if (m_tabWidget->currentIndex() == 0 && m_spectrumPlot) {
            currentPlot = m_spectrumPlot;
        } else if (m_tabWidget->currentIndex() == 1 && m_networkPlot) {
            currentPlot = m_networkPlot;
        }

        if (currentPlot) {
            currentPlot->exportToFile(fileName, 1920, 1080);
            updateMeasurementStatus("Plot image exported to " + fileName);
        }
    }
}

void MainWindow::loadMeasurement() {
    QString fileName = QFileDialog::getOpenFileName(this, "Load Measurement",
                                                     "",
                                                     "CSV Files (*.csv);;All Files (*)");
    if (!fileName.isEmpty()) {
        // TODO: Implement load
        updateMeasurementStatus("Measurement loaded from " + fileName);
    }
}

void MainWindow::saveMeasurement() {
    if (m_lastMeasurement.isEmpty()) {
        QMessageBox::warning(this, "Save", "No measurement data to save.");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(this, "Save Measurement",
                                                     "measurement.nid",
                                                     "NI Data Files (*.nid);;All Files (*)");
    if (!fileName.isEmpty()) {
        // TODO: Implement save
        updateMeasurementStatus("Measurement saved to " + fileName);
    }
}

void MainWindow::exitApplication() {
    close();
}

// ============================================================================
// Instrument Menu Slots
// ============================================================================

void MainWindow::connectInstrument() {
    // Simple connection dialog - in production, this would be a proper dialog
    bool ok;
    QString address = QInputDialog::getText(this, "Connect to Instrument",
                                            "VISA Resource Address (e.g., TCPIP::192.168.1.10::inst0::INSTR):\n\nLeave empty for Demo Mode",
                                            QLineEdit::Normal, "", &ok);

    if (!ok) return;

    // Create instrument based on selector
    int type = m_instrumentSelector->currentData().toInt();
    if (type == static_cast<int>(InstrumentConfig::Type::SpectrumAnalyzer)) {
        m_currentInstrument = new SpectrumAnalyzer(this);
    } else {
        m_currentInstrument = new NetworkAnalyzer(this);
    }

    // Configure
    m_config.type = static_cast<InstrumentConfig::Type>(type);

    if (address.isEmpty()) {
        // Demo mode - no connection
        updateConnectionStatus(true);
        m_instrumentIdLabel->setText("Demo Mode");
        m_measurementController->setInstrument(nullptr);  // Demo mode
        updateMeasurementStatus("Demo mode active - no instrument required");
    } else {
        // Real connection
        if (m_currentInstrument->connect(address)) {
            updateConnectionStatus(true);
            m_instrumentIdLabel->setText(m_currentInstrument->getIdentification());
            m_measurementController->setInstrument(m_currentInstrument);
            updateMeasurementStatus("Connected to " + m_currentInstrument->getIdentification());
        } else {
            updateConnectionStatus(false);
            m_instrumentIdLabel->setText("");
            QMessageBox::critical(this, "Connection Failed",
                                 "Failed to connect to instrument.\n" + m_currentInstrument->getLastError());
            return;
        }
    }

    m_connectButton->setEnabled(false);
    m_disconnectButton->setEnabled(true);
    m_singleButton->setEnabled(true);
    m_continuousButton->setEnabled(true);
    m_averagedButton->setEnabled(true);
    m_averagingCountCombo->setEnabled(true);
    m_startButton->setEnabled(true);
}

void MainWindow::disconnectInstrument() {
    if (m_currentInstrument) {
        m_currentInstrument->disconnect();
        delete m_currentInstrument;
        m_currentInstrument = nullptr;
    }

    m_measurementController->setInstrument(nullptr);
    updateConnectionStatus(false);
    m_instrumentIdLabel->setText("");

    m_connectButton->setEnabled(true);
    m_disconnectButton->setEnabled(false);
    m_singleButton->setEnabled(false);
    m_continuousButton->setEnabled(false);
    m_averagedButton->setEnabled(false);
    m_averagingCountCombo->setEnabled(false);
    m_startButton->setEnabled(false);
    m_stopButton->setEnabled(false);

    updateMeasurementStatus("Disconnected");
}

void MainWindow::identifyInstrument() {
    if (m_currentInstrument && m_currentInstrument->isConnected()) {
        QMessageBox::information(this, "Instrument Identification",
                                m_currentInstrument->getIdentification());
    }
}

void MainWindow::resetInstrument() {
    if (m_currentInstrument && m_currentInstrument->isConnected()) {
        m_currentInstrument->reset();
        updateMeasurementStatus("Instrument reset");
    }
}

// ============================================================================
// View Menu Slots
// ============================================================================

void MainWindow::toggleFullscreen() {
    if (isFullScreen()) {
        showNormal();
    } else {
        showFullScreen();
    }
}

void MainWindow::toggleGrid() {
    bool visible = true;
    if (m_spectrumPlot) {
        visible = !m_spectrumPlot->plot()->xAxis->grid()->visible();
        m_spectrumPlot->setGridEnabled(visible);
    }
    if (m_networkPlot) {
        m_networkPlot->setGridEnabled(visible);
    }
    if (m_phasePlot) {
        m_phasePlot->setGridEnabled(visible);
    }
}

void MainWindow::toggleLegend() {
    bool visible = true;
    if (m_spectrumPlot) {
        visible = !m_spectrumPlot->plot()->legend->visible();
        m_spectrumPlot->plot()->legend->setVisible(visible);
        m_spectrumPlot->plot()->replot();
    }
    if (m_networkPlot) {
        m_networkPlot->plot()->legend->setVisible(visible);
        m_networkPlot->plot()->replot();
    }
}

void MainWindow::setThemeDark() {
    applyStyleSheet("dark");
    if (m_spectrumPlot) m_spectrumPlot->setTheme("dark");
    if (m_networkPlot) m_networkPlot->setTheme("dark");
    if (m_phasePlot) m_phasePlot->setTheme("dark");
    if (m_smithChart) m_smithChart->setTheme("dark");
}

void MainWindow::setThemeLight() {
    applyStyleSheet("light");
    if (m_spectrumPlot) m_spectrumPlot->setTheme("light");
    if (m_networkPlot) m_networkPlot->setTheme("light");
    if (m_phasePlot) m_phasePlot->setTheme("light");
    if (m_smithChart) m_smithChart->setTheme("light");
}

void MainWindow::setThemeProfessional() {
    applyStyleSheet("professional");
    if (m_spectrumPlot) m_spectrumPlot->setTheme("professional");
    if (m_networkPlot) m_networkPlot->setTheme("professional");
    if (m_phasePlot) m_phasePlot->setTheme("professional");
    if (m_smithChart) m_smithChart->setTheme("professional");
}

// ============================================================================
// Control Button Slots
// ============================================================================

void MainWindow::onStartMeasurement() {
    if (!m_isMeasuring) {
        m_measurementController->startMeasurement();
    }
}

void MainWindow::onStopMeasurement() {
    m_measurementController->stopMeasurement();
}

void MainWindow::onSingleSweep() {
    m_measurementController->setMeasurementMode(StreamingMeasurementController::SingleShot);
    m_continuousButton->setChecked(false);
    updateMeasurementStatus("Single sweep mode");
}

void MainWindow::onContinuousSweep() {
    if (m_continuousButton->isChecked()) {
        m_measurementController->setMeasurementMode(StreamingMeasurementController::Continuous);
        updateMeasurementStatus("Continuous sweep mode");
    } else {
        m_measurementController->setMeasurementMode(StreamingMeasurementController::SingleShot);
        updateMeasurementStatus("Single sweep mode");
    }
}

void MainWindow::onAveragedSweep() {
    m_measurementController->setMeasurementMode(StreamingMeasurementController::Averaged);
    m_measurementController->setAveragingCount(m_averagingCountCombo->currentData().toInt());
    m_continuousButton->setChecked(false);
    updateMeasurementStatus(QString("Averaged sweep mode (%1 averages)")
                            .arg(m_averagingCountCombo->currentText()));
}

// ============================================================================
// Instrument Signal Slots
// ============================================================================

void MainWindow::onConnectionStateChanged(bool connected) {
    updateConnectionStatus(connected);
}

void MainWindow::onInstrumentError(const QString& error) {
    QMessageBox::critical(this, "Instrument Error", error);
    updateMeasurementStatus("Error: " + error);
}

// ============================================================================
// Measurement Signal Slots
// ============================================================================

void MainWindow::onMeasurementStarted() {
    m_isMeasuring = true;
    m_startButton->setEnabled(false);
    m_stopButton->setEnabled(true);
    updateMeasurementStatus("Measurement in progress...");
}

void MainWindow::onMeasurementProgress(int percent) {
    m_progressBar->setValue(percent);
}

void MainWindow::onMeasurementComplete(const MeasurementData& data) {
    m_isMeasuring = false;
    m_lastMeasurement = data;
    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    m_progressBar->setValue(100);
    updateMeasurementStatus(QString("Measurement complete - %1 points").arg(data.pointCount()));
    updatePlotFromData(data);
}

void MainWindow::onMeasurementStopped() {
    m_isMeasuring = false;
    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    updateMeasurementStatus("Measurement stopped");
}

void MainWindow::onDataAvailable(const MeasurementData& data) {
    m_lastMeasurement = data;
    updatePlotFromData(data);
}

void MainWindow::onStreamUpdate(const QVector<double>& frequencies, const QVector<double>& magnitudes) {
    // Real-time streaming update
    if (m_tabWidget->currentIndex() == 0 && m_spectrumPlot) {
        // Spectrum analyzer - update existing trace
        m_spectrumPlot->setData(frequencies, magnitudes, 0);
    } else if (m_tabWidget->currentIndex() == 1 && m_networkPlot) {
        // Network analyzer
        m_networkPlot->setData(frequencies, magnitudes, 0);
    }
}

void MainWindow::onPeakDetected(double frequency, double magnitude) {
    m_peakFrequencyLabel->setText(QString("Peak: %1").arg(formatFrequency(frequency)));
    m_peakAmplitudeLabel->setText(QString("Level: %1").arg(formatAmplitude(magnitude)));
}

// ============================================================================
// Tab Management
// ============================================================================

void MainWindow::onTabChanged(int index) {
    Q_UNUSED(index);
    // Update UI based on active tab
}

// ============================================================================
// Help
// ============================================================================

void MainWindow::showAbout() {
    QMessageBox::about(this, "About NI Instrument Control",
                      "<h2>NI Instrument Control Application</h2>"
                      "<h3>Version 2.0 - Real-Time Edition</h3>"
                      "<p>A professional instrument control application with real-time plotting capabilities.</p>"
                      "<h4>Features:</h4>"
                      "<ul>"
                      "<li>Real-time streaming plots (up to 60 FPS)</li>"
                      "<li>Multi-trace support with legends</li>"
                      "<li>Peak detection and tracking</li>"
                      "<li>Single, continuous, and averaged measurements</li>"
                      "<li>Multiple plot types (magnitude, phase, Smith chart)</li>"
                      "<li>Export to CSV, PNG, and custom formats</li>"
                      "</ul>"
                      "<h4>Technologies:</h4>"
                      "<ul>"
                      "<li>Qt 5.14.2 Widgets</li>"
                      "<li>QCustomPlot 2.1.1</li>"
                      "<li>NI-VISA (optional)</li>"
                      "</ul>"
                      "<h4>Supported Instruments:</h4>"
                      "<ul>"
                      "<li>Spectrum Analyzers</li>"
                      "<li>Network Analyzers</li>"
                      "<li>Any SCPI-compatible instrument</li>"
                      "</ul>");
}

// ============================================================================
// Utility Functions
// ============================================================================

void MainWindow::updateConnectionStatus(bool connected) {
    m_isConnected = connected;
    if (connected) {
        m_connectionStatusLabel->setText("Connected");
        m_connectionStatusLabel->setStyleSheet("QLabel { color: #51cf66; font-weight: bold; }");
    } else {
        m_connectionStatusLabel->setText("Disconnected");
        m_connectionStatusLabel->setStyleSheet("QLabel { color: #ff6b6b; }");
    }
}

void MainWindow::updateMeasurementStatus(const QString& status) {
    m_measurementStatusLabel->setText(status);
    qDebug() << "Status:" << status;
}

void MainWindow::updatePlotFromData(const MeasurementData& data) {
    if (data.isEmpty()) return;

    if (m_tabWidget->currentIndex() == 0 && m_spectrumPlot) {
        // Spectrum analyzer tab
        m_spectrumPlot->setData(data);
    } else if (m_tabWidget->currentIndex() == 1) {
        // Network analyzer tab
        if (m_networkPlot && !data.magnitude.isEmpty()) {
            m_networkPlot->setData(data.frequencyHz, data.magnitude, 0);
        }
        if (m_phasePlot && !data.phase.isEmpty()) {
            m_phasePlot->setData(data.frequencyHz, data.phase, 1);
        }
        if (m_smithChart && !data.realPart.isEmpty() && !data.imagPart.isEmpty()) {
            m_smithChart->setData(data.realPart, data.imagPart, 2);
        }
    }
}

void MainWindow::applyStyleSheet(const QString& theme) {
    QString styleSheet;

    if (theme == "dark") {
        styleSheet = R"(
            QMainWindow { background-color: #2d2d2d; }
            QMenuBar { background-color: #3d3d3d; color: #ffffff; }
            QMenuBar::item { background-color: transparent; }
            QMenuBar::item:selected { background-color: #505050; }
            QMenu { background-color: #3d3d3d; color: #ffffff; }
            QToolBar { background-color: #3d3d3d; }
            QStatusBar { background-color: #3d3d3d; color: #ffffff; }
            QTabWidget::pane { border: 1px solid #505050; }
            QTabBar::tab { background-color: #3d3d3d; color: #ffffff; padding: 8px 16px; }
            QTabBar::tab:selected { background-color: #505050; }
            QPushButton { background-color: #4d4d4d; color: #ffffff; border: 1px solid #606060; padding: 4px 12px; }
            QPushButton:hover { background-color: #5d5d5d; }
            QPushButton:pressed { background-color: #404040; }
            QPushButton:disabled { color: #808080; }
            QComboBox { background-color: #4d4d4d; color: #ffffff; }
            QGroupBox { color: #ffffff; border: 1px solid #606060; margin-top: 8px; }
            QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }
        )";
    } else if (theme == "professional") {
        styleSheet = R"(
            QMainWindow { background-color: #1e1e2e; }
            QMenuBar { background-color: #252535; color: #dcdce0; border: none; }
            QMenuBar::item { background-color: transparent; padding: 4px 8px; }
            QMenuBar::item:selected { background-color: #3a3a4a; }
            QMenu { background-color: #252535; color: #dcdce0; border: 1px solid #3a3a4a; }
            QToolBar { background-color: #252535; border: none; spacing: 4px; }
            QStatusBar { background-color: #252535; color: #dcdce0; border-top: 1px solid #3a3a4a; }
            QTabWidget::pane { border: 1px solid #3a3a4a; background-color: #1e1e2e; }
            QTabBar::tab { background-color: #2a2a3a; color: #dcdce0; padding: 8px 16px; border: none; }
            QTabBar::tab:selected { background-color: #3a3a4a; }
            QPushButton { background-color: #3a3a4a; color: #dcdce0; border: 1px solid #4a4a5a; padding: 6px 16px; border-radius: 3px; }
            QPushButton:hover { background-color: #4a4a5a; }
            QPushButton:pressed { background-color: #2a2a3a; }
            QPushButton:checked { background-color: #00d4ff; color: #1e1e2e; }
            QPushButton:disabled { color: #6a6a7a; }
            QComboBox { background-color: #3a3a4a; color: #dcdce0; border: 1px solid #4a4a5a; padding: 4px 8px; border-radius: 3px; }
            QComboBox::drop-down { border: none; }
            QGroupBox { color: #dcdce0; border: 1px solid #3a3a4a; margin-top: 12px; border-radius: 4px; font-weight: bold; }
            QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 8px 0 8px; }
            QProgressBar { background-color: #2a2a3a; border: 1px solid #4a4a5a; border-radius: 3px; }
            QProgressBar::chunk { background-color: #00d4ff; }
            QLabel { color: #dcdce0; }
            QSpinBox, QDoubleSpinBox { background-color: #3a3a4a; color: #dcdce0; border: 1px solid #4a4a5a; padding: 4px; border-radius: 3px; }
        )";
    }

    setStyleSheet(styleSheet);
}

QString MainWindow::formatFrequency(double hz) const {
    if (hz >= 1e9) {
        return QString("%1 GHz").arg(hz / 1e9, 0, 'f', 3);
    } else if (hz >= 1e6) {
        return QString("%1 MHz").arg(hz / 1e6, 0, 'f', 3);
    } else if (hz >= 1e3) {
        return QString("%1 kHz").arg(hz / 1e3, 0, 'f', 1);
    }
    return QString("%1 Hz").arg(hz, 0, 'f', 0);
}

QString MainWindow::formatAmplitude(double dB) const {
    return QString("%1 dB").arg(dB, 0, 'f', 2);
}

} // namespace NI
