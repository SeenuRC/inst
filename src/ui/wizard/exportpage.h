#ifndef EXPORTPAGE_H
#define EXPORTPAGE_H

#include <QWizardPage>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QGroupBox>
#include <QGridLayout>

namespace NI {

class ExportPage : public QWizardPage {
    Q_OBJECT

public:
    explicit ExportPage(QWidget* parent = nullptr);

    void initializePage() override;
    bool validatePage() override;

private slots:
    void onBrowseCsvClicked();
    void onBrowseImageClicked();
    void onSaveClicked();

private:
    void setupUi();
    void saveCsvData();
    void savePngImage();

    QLineEdit* m_csvPathEdit;
    QLineEdit* m_imagePathEdit;
    QPushButton* m_browseCsvButton;
    QPushButton* m_browseImageButton;
    QPushButton* m_saveButton;
    QCheckBox* m_includeMetadataCheck;
    QLabel* m_statusLabel;
};

} // namespace NI

#endif // EXPORTPAGE_H
