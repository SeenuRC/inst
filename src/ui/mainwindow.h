#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QStatusBar>
#include <QLabel>
#include <QProgressBar>
#include <QComboBox>
#include <QPushButton>
#include <QSplitter>
#include "../instrument/instrument.h"
#include "../core/models/instrumentconfig.h"
#include "../core/models/measurementdata.h"
#include "../core/controllers/streamingmeasurementcontroller.h"
#include "plots/realtimeplotwidget.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

namespace NI {

/**
 * @brief Main application window with real-time plotting
 *
 * Features:
 * - Tabbed interface for Spectrum/Network analyzers
 * - Real-time streaming plot display
 * - Instrument connection management
 * - Measurement controls (single, continuous, averaged)
 * - Export functionality
 * - Status bar with connection and measurement status
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    enum TabType {
        SpectrumAnalyzerTab,
        NetworkAnalyzerTab
    };

    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    // File menu
    void newMeasurement();
    void exportData();
    void exportPlotImage();
    void loadMeasurement();
    void saveMeasurement();
    void exitApplication();

    // Instrument menu
    void connectInstrument();
    void disconnectInstrument();
    void identifyInstrument();
    void resetInstrument();

    // View menu
    void toggleFullscreen();
    void toggleGrid();
    void toggleLegend();
    void setThemeDark();
    void setThemeLight();
    void setThemeProfessional();

    // Help menu
    void showAbout();

    // Control buttons
    void onStartMeasurement();
    void onStopMeasurement();
    void onSingleSweep();
    void onContinuousSweep();
    void onAveragedSweep();

    // Instrument signals
    void onConnectionStateChanged(bool connected);
    void onInstrumentError(const QString& error);

    // Measurement signals
    void onMeasurementStarted();
    void onMeasurementProgress(int percent);
    void onMeasurementComplete(const MeasurementData& data);
    void onMeasurementStopped();
    void onDataAvailable(const MeasurementData& data);
    void onStreamUpdate(const QVector<double>& frequencies, const QVector<double>& magnitudes);
    void onPeakDetected(double frequency, double magnitude);

    // Tab management
    void onTabChanged(int index);

private:
    void setupUi();
    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    void setupCentralWidget();
    void setupSpectrumAnalyzerTab();
    void setupNetworkAnalyzerTab();

    void updateConnectionStatus(bool connected);
    void updateMeasurementStatus(const QString& status);
    void updatePlotFromData(const MeasurementData& data);

    void applyStyleSheet(const QString& theme);
    QString formatFrequency(double hz) const;
    QString formatAmplitude(double dB) const;

    Ui::MainWindow *ui = nullptr;

    // Instruments
    Instrument* m_currentInstrument = nullptr;
    InstrumentConfig m_config;

    // Controllers
    StreamingMeasurementController* m_measurementController = nullptr;

    // UI Components
    QTabWidget* m_tabWidget = nullptr;
    RealTimePlotWidget* m_spectrumPlot = nullptr;
    RealTimePlotWidget* m_networkPlot = nullptr;
    RealTimePlotWidget* m_smithChart = nullptr;
    RealTimePlotWidget* m_phasePlot = nullptr;

    // Controls
    QComboBox* m_instrumentSelector = nullptr;
    QPushButton* m_connectButton = nullptr;
    QPushButton* m_disconnectButton = nullptr;
    QPushButton* m_startButton = nullptr;
    QPushButton* m_stopButton = nullptr;
    QPushButton* m_singleButton = nullptr;
    QPushButton* m_continuousButton = nullptr;
    QPushButton* m_averagedButton = nullptr;
    QComboBox* m_averagingCountCombo = nullptr;
    QProgressBar* m_progressBar = nullptr;

    // Status bar
    QLabel* m_connectionStatusLabel = nullptr;
    QLabel* m_instrumentIdLabel = nullptr;
    QLabel* m_measurementStatusLabel = nullptr;
    QLabel* m_peakFrequencyLabel = nullptr;
    QLabel* m_peakAmplitudeLabel = nullptr;

    // State
    bool m_isConnected = false;
    bool m_isMeasuring = false;
    MeasurementData m_lastMeasurement;
};

} // namespace NI

#endif // MAINWINDOW_H
