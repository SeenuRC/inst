#ifndef FREQUENCYCONFIGPAGE_H
#define FREQUENCYCONFIGPAGE_H

#include <QWizardPage>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QRadioButton>
#include <QButtonGroup>
#include <QGroupBox>
#include <QGridLayout>

#include <QDoubleSpinBox>
#include <QRadioButton>

QT_BEGIN_NAMESPACE
namespace Ui { class FrequencyConfigPage; }
QT_END_NAMESPACE

namespace NI {

class FrequencyConfigPage : public QWizardPage {
    Q_OBJECT

public:
    explicit FrequencyConfigPage(QWidget* parent = nullptr);
    ~FrequencyConfigPage() override;

    void initializePage() override;
    bool validatePage() override;
    int nextId() const override { return 2; }
    bool isComplete() const override;

private slots:
    void updateSpan();

private:
    void setupUi(); // Keep this if it's still needed for manual setup, otherwise remove. Assuming it's still needed for non-UI elements or custom setup.
    Ui::FrequencyConfigPage *ui;
};

} // namespace NI

#endif
