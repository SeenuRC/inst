#ifndef TRIGGERPAGE_H
#define TRIGGERPAGE_H

#include <QWizardPage>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QGroupBox>
#include <QGridLayout>

#include <QComboBox>
#include <QDoubleSpinBox>

QT_BEGIN_NAMESPACE
namespace Ui { class TriggerPage; }
QT_END_NAMESPACE

namespace NI {

class TriggerPage : public QWizardPage {
    Q_OBJECT

public:
    explicit TriggerPage(QWidget* parent = nullptr);
    ~TriggerPage() override;

    void initializePage() override;
    int nextId() const override { return 5; }

private:
    Ui::TriggerPage *ui;
};

} // namespace NI

#endif
