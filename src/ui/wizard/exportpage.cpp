#include "exportpage.h"
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>
#include <QPixmap>
#include <QPainter>
#include "../plots/magnitudeplotwidget.h"

namespace NI {

ExportPage::ExportPage(QWidget* parent)
    : QWizardPage(parent) {

    setTitle("Step 7: Export Results");
    setSubTitle("Save measurement data and plot images.");

    setupUi();
}

void ExportPage::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);

    auto* csvGroup = new QGroupBox("CSV Data Export");
    auto* csvLayout = new QGridLayout();

    csvLayout->addWidget(new QLabel("CSV File:"), 0, 0);
    m_csvPathEdit = new QLineEdit();
    csvLayout->addWidget(m_csvPathEdit, 0, 1);

    m_browseCsvButton = new QPushButton("Browse...");
    csvLayout->addWidget(m_browseCsvButton, 0, 2);
    connect(m_browseCsvButton, &QPushButton::clicked,
            this, &ExportPage::onBrowseCsvClicked);

    csvGroup->setLayout(csvLayout);
    mainLayout->addWidget(csvGroup);

    auto* imgGroup = new QGroupBox("Image Export");
    auto* imgLayout = new QGridLayout();

    imgLayout->addWidget(new QLabel("Image File:"), 0, 0);
    m_imagePathEdit = new QLineEdit();
    imgLayout->addWidget(m_imagePathEdit, 0, 1);

    m_browseImageButton = new QPushButton("Browse...");
    imgLayout->addWidget(m_browseImageButton, 0, 2);
    connect(m_browseImageButton, &QPushButton::clicked,
            this, &ExportPage::onBrowseImageClicked);

    imgGroup->setLayout(imgLayout);
    mainLayout->addWidget(imgGroup);

    auto* optionsGroup = new QGroupBox("Options");
    auto* optionsLayout = new QVBoxLayout();

    m_includeMetadataCheck = new QCheckBox("Include metadata in CSV");
    m_includeMetadataCheck->setChecked(true);
    optionsLayout->addWidget(m_includeMetadataCheck);

    optionsGroup->setLayout(optionsLayout);
    mainLayout->addWidget(optionsGroup);

    m_saveButton = new QPushButton("Save Files");
    connect(m_saveButton, &QPushButton::clicked, this, &ExportPage::onSaveClicked);
    mainLayout->addWidget(m_saveButton);

    m_statusLabel = new QLabel("Ready to save");
    mainLayout->addWidget(m_statusLabel);

    mainLayout->addStretch();
}

void ExportPage::initializePage() {
    QString basePath = "D:/NI_Inst_Plot/Measurement_"
                     + QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");

    m_csvPathEdit->setText(basePath + ".csv");
    m_imagePathEdit->setText(basePath + ".png");
}

void ExportPage::onBrowseCsvClicked() {
    QString path = QFileDialog::getSaveFileName(this, "Save CSV",
                                                m_csvPathEdit->text(),
                                                "CSV Files (*.csv)");
    if (!path.isEmpty()) {
        m_csvPathEdit->setText(path);
    }
}

void ExportPage::onBrowseImageClicked() {
    QString path = QFileDialog::getSaveFileName(this, "Save Image",
                                                m_imagePathEdit->text(),
                                                "PNG Files (*.png)");
    if (!path.isEmpty()) {
        m_imagePathEdit->setText(path);
    }
}

bool ExportPage::validatePage() {
    return true;
}

void ExportPage::onSaveClicked() {
    m_statusLabel->setText("Saving...");

    try {
        saveCsvData();
        savePngImage();

        m_statusLabel->setText("Files saved successfully!");
        m_statusLabel->setStyleSheet("color: green;");

        QMessageBox::information(this, "Export Complete",
                                "Measurement data and image saved successfully.");
    } catch (const std::exception& e) {
        m_statusLabel->setText("Save failed: " + QString(e.what()));
        m_statusLabel->setStyleSheet("color: red;");
    }
}

void ExportPage::saveCsvData() {
    QString path = m_csvPathEdit->text();
    if (path.isEmpty()) return;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        throw std::runtime_error("Failed to open CSV file for writing");
    }

    QTextStream out(&file);

    if (m_includeMetadataCheck->isChecked()) {
        out << "# Measurement Data Export\n";
        out << "# Date: " << QDateTime::currentDateTime().toString() << "\n";
        out << "# Instrument: " << field("visaAddress").toString() << "\n";
        out << "\n";
    }

    out << "Frequency (Hz),Magnitude (dB)\n";

    MeasurementData data = wizard()->property("measurementData").value<MeasurementData>();

    for (int i = 0; i < data.pointCount(); ++i) {
        out << data.frequencyHz[i] << "," << data.magnitude[i] << "\n";
    }

    file.close();
}

void ExportPage::savePngImage() {
    QString path = m_imagePathEdit->text();
    if (path.isEmpty()) return;

    QPixmap pixmap(800, 600);
    pixmap.fill(Qt::white);

    QPainter painter(&pixmap);
    painter.drawText(400, 300, "Measurement Plot");
    painter.end();

    if (!pixmap.save(path)) {
        throw std::runtime_error("Failed to save image file");
    }
}

} // namespace NI
