#include "mainwindow.h"
#include "wizard/connectionpage.h"
#include "wizard/frequencyconfigpage.h"
#include "wizard/amplitudeconfigpage.h"
#include "wizard/resolutionpage.h"
#include "wizard/triggerpage.h"
#include "wizard/measurementpage.h"
#include "wizard/exportpage.h"
#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QMessageBox>
#include "../instrument/spectrumanalyzer.h"
#include "../instrument/networkanalyzer.h"

namespace NI {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), m_currentInstrument(nullptr) {

    setWindowTitle("NI Instrument Measurement Application");
    resize(1000, 700);

    setupUi();
    createActions();
    createMenus();
    updateStatusBar();
}

MainWindow::~MainWindow() {
    delete m_currentInstrument;
}

void MainWindow::setupUi() {
    m_statusLabel = new QLabel("Ready");
    m_connectionLabel = new QLabel("Not Connected");

    statusBar()->addWidget(m_statusLabel, 1);
    statusBar()->addPermanentWidget(m_connectionLabel);

    m_wizard = new QWizard(this);
    m_wizard->setWindowTitle("Measurement Wizard");
    m_wizard->setMinimumSize(900, 700);
    m_wizard->setOption(QWizard::HaveHelpButton, false);

    m_wizard->addPage(new ConnectionPage(this));
    m_wizard->addPage(new FrequencyConfigPage(this));
    m_wizard->addPage(new AmplitudeConfigPage(this));
    m_wizard->addPage(new ResolutionPage(this));
    m_wizard->addPage(new TriggerPage(this));
    m_wizard->addPage(new MeasurementPage(this));
    m_wizard->addPage(new ExportPage(this));

    connect(m_wizard, &QWizard::accepted, this, [this]() {
        QMessageBox::information(this, "Complete",
                                "Measurement wizard completed successfully!");
    });
}

void MainWindow::createActions() {
    QAction* newMeasurementAction = new QAction("New Measurement...", this);
    newMeasurementAction->setShortcut(QKeySequence::New);
    connect(newMeasurementAction, &QAction::triggered, this, &MainWindow::startNewMeasurement);

    QAction* exitAction = new QAction("Exit", this);
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);

    QAction* aboutAction = new QAction("About...", this);
    connect(aboutAction, &QAction::triggered, this, &MainWindow::showAbout);

    setProperty("newMeasurementAction", QVariant::fromValue(newMeasurementAction));
    setProperty("exitAction", QVariant::fromValue(exitAction));
    setProperty("aboutAction", QVariant::fromValue(aboutAction));
}

void MainWindow::createMenus() {
    QMenu* fileMenu = menuBar()->addMenu("&File");
    fileMenu->addAction(property("newMeasurementAction").value<QAction*>());
    fileMenu->addSeparator();
    fileMenu->addAction(property("exitAction").value<QAction*>());

    QMenu* helpMenu = menuBar()->addMenu("&Help");
    helpMenu->addAction(property("aboutAction").value<QAction*>());
}

void MainWindow::startNewMeasurement() {
    m_wizard->restart();
    m_wizard->show();
}

void MainWindow::showAbout() {
    QMessageBox::about(this, "About NI Instrument Measurement",
                      "NI Instrument Control Application\n\n"
                      "Version 1.0.0\n\n"
                      "Technologies:\n"
                      "• Qt 5.14.2\n"
                      "• QCustomPlot 2.x\n"
                      "• NI-VISA\n\n"
                      "Supported Instruments:\n"
                      "• Spectrum Analyzers\n"
                      "• Network Analyzers\n\n"
                      "SCPI Compatible Instruments:\n"
                      "• Keysight / Agilent / HP\n"
                      "• Rohde & Schwarz\n"
                      "• Anritsu\n"
                      "• And more...");
}

void MainWindow::onConnectionStateChanged(bool connected) {
    if (connected) {
        m_connectionLabel->setText("Connected");
        m_connectionLabel->setStyleSheet("color: green;");
        m_statusLabel->setText("Ready");
    } else {
        m_connectionLabel->setText("Not Connected");
        m_connectionLabel->setStyleSheet("color: red;");
        m_statusLabel->setText("Disconnected");
    }
}

void MainWindow::onMeasurementComplete(const MeasurementData& data) {
    m_lastMeasurement = data;
    m_statusLabel->setText(QString("Measurement complete: %1 points").arg(data.pointCount()));
}

void MainWindow::updateStatusBar() {
    m_statusLabel->setText("Ready - Select File > New Measurement to begin");
}

} // namespace NI
