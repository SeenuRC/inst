#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWizard>
#include <QStatusBar>
#include <QLabel>
#include "../instrument/instrument.h"
#include "../core/models/instrumentconfig.h"
#include "../core/models/measurementdata.h"

namespace NI {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void startNewMeasurement();
    void showAbout();
    void onConnectionStateChanged(bool connected);
    void onMeasurementComplete(const MeasurementData& data);

private:
    void setupUi();
    void createActions();
    void createMenus();
    void updateStatusBar();

    QWizard* m_wizard;
    QLabel* m_statusLabel;
    QLabel* m_connectionLabel;
    Instrument* m_currentInstrument;
    InstrumentConfig m_config;
    MeasurementData m_lastMeasurement;
};

} // namespace NI

#endif // MAINWINDOW_H
