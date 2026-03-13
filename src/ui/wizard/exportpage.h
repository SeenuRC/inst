#ifndef EXPORTPAGE_H
#define EXPORTPAGE_H

#include <QWizardPage>

QT_BEGIN_NAMESPACE
namespace Ui { class ExportPage; }
QT_END_NAMESPACE

namespace NI {

class ExportPage : public QWizardPage {
    Q_OBJECT

public:
    explicit ExportPage(QWidget* parent = nullptr);
    ~ExportPage() override;

    void initializePage() override;
    bool validatePage() override;

private slots:
    void onExportClicked();

private:
    Ui::ExportPage *ui;
};

} // namespace NI

#endif // EXPORTPAGE_H
