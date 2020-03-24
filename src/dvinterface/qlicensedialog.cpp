#include "qlicensedialog.h"

#include <QFile>

namespace dview {

QLicenseDialog::QLicenseDialog(QWidget *parent) :
    QDialog(parent)
{
    setupUi(this);

    setAttribute(Qt::WA_DeleteOnClose);

    QFile copyrightFile(":/COPYRIGHT");

    if (copyrightFile.open(QFile::ReadOnly | QFile::Text))
    {
        m_copyrightTextBrowser->setPlainText(copyrightFile.readAll());
        copyrightFile.close();
    }

    QFile licenseFile(":/LICENSE");

    if (licenseFile.open(QFile::ReadOnly | QFile::Text))
    {
        m_licenseTextBrowser->setPlainText(licenseFile.readAll());
        licenseFile.close();
    }

    QFile noticeFile(":/NOTICE");

    if (noticeFile.open(QFile::ReadOnly | QFile::Text))
    {
        m_thirdPartyLicensesTextBrowser->setPlainText(noticeFile.readAll());
        noticeFile.close();
    }
}

} 
