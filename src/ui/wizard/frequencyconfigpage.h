#ifndef FREQUENCYCONFIGPAGE_H
#define FREQUENCYCONFIGPAGE_H

#include <QWizardPage>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QRadioButton>
#include <QButtonGroup>
#include <QGroupBox>
#include <QGridLayout>

namespace NI {

class FrequencyConfigPage : public QWizardPage {
    Q_OBJECT

public:
    explicit FrequencyConfigPage(QWidget* parent = nullptr);

    void initializePage() override;
    bool validatePage() override;
    int nextId() const override { return 2; }

private slots:
    void onFrequencyChanged();

private:
    void setupUi();

    QDoubleSpinBox* m_startFreqSpin;
    QDoubleSpinBox* m_stopFreqSpin;
    QDoubleSpinBox* m_spanSpin;
    QSpinBox* m_pointsSpin;
    QButtonGroup* m_sweepTypeGroup;
    QRadioButton* m_linearRadio;
    QRadioButton* m_logRadio;
};

} // namespace NI

#endif
