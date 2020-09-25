#include "qcustomwindowleveldialog.h"
#include "logging.h"

namespace dview {

QCustomWindowLevelDialog::QCustomWindowLevelDialog(QDialog *parent)
 : QDialog(parent)
{
    setupUi(this);
    createConnections();
}

QCustomWindowLevelDialog::~QCustomWindowLevelDialog()
{
}

void QCustomWindowLevelDialog::setDefaultWindowLevel(double window, double level)
{
    m_windowSpinBox->setValue(window);
    m_levelSpinBox->setValue(level);
}

void QCustomWindowLevelDialog::createConnections()
{
    connect(m_buttonBox, &QDialogButtonBox::accepted, this, &QCustomWindowLevelDialog::confirmWindowLevel);
    connect(m_buttonBox, &QDialogButtonBox::rejected, this, &QCustomWindowLevelDialog::close);
}

void QCustomWindowLevelDialog::confirmWindowLevel()
{
    
    if (m_windowSpinBox->value())
    {
        
        DEBUG_LOG("Falta validar el valor del window");
    }
    if (m_levelSpinBox->value())
    {
        
        DEBUG_LOG("Falta validar el valor del level");
    }

    emit windowLevel(m_windowSpinBox->value(), m_levelSpinBox->value());
    this->close();
}

};
