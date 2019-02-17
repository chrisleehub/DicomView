#include "qmedicaldeviceinformationdialog.h"

#include "interfacesettings.h"
#include "dicomviewerapplication.h"

namespace dview {

QMedicalDeviceInformationDialog::QMedicalDeviceInformationDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUi(this);

    this->setAttribute(Qt::WA_DeleteOnClose);

    this->setWindowTitle(this->windowTitle().arg(ApplicationNameString));
    m_titleLabel->setText(m_titleLabel->text().arg(ApplicationNameString));
    m_textBrowser->setHtml(m_textBrowser->toHtml().arg(ApplicationNameString));

    Settings settings;
    bool dontShowAgain = settings.getValue(InterfaceSettings::DontShowMedicalDeviceInformationDialog).toBool();
    m_dontShowAgainCheckBox->setChecked(dontShowAgain);
}

QMedicalDeviceInformationDialog::~QMedicalDeviceInformationDialog()
{
    Settings settings;
    settings.setValue(InterfaceSettings::DontShowMedicalDeviceInformationDialog, m_dontShowAgainCheckBox->isChecked());
}

} 
