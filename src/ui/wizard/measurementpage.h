#ifndef MEASUREMENTPAGE_H
#define MEASUREMENTPAGE_H

#include <QWizardPage>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui { class MeasurementPage; }
QT_END_NAMESPACE

namespace NI {

class MeasurementPage : public QWizardPage {
    Q_OBJECT

public:
    explicit MeasurementPage(QWidget* parent = nullptr);
    ~MeasurementPage() override;

    void initializePage() override;
    void cleanupPage() override;
    int nextId() const override { return 6; }

private slots:
    void onStartClicked();
    void onStopClicked();
    void onAbortClicked();

private:
    Ui::MeasurementPage *ui;
};

} // namespace NI

#endif // MEASUREMENTPAGE_H
