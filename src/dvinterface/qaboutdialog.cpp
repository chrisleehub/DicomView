#include "qaboutdialog.h"

#include "dicomviewerapplication.h"
#ifdef DICOMVIEWER_CE
#include "qceaboutcontent.h"
#endif

#include <QDateTime>
#include <QMessageBox>
#include <QPushButton>

namespace dview {

QAboutDialog::QAboutDialog(QWidget *parent)
 : QDialog(parent), m_dontClose(false)
{
    setupUi(this);

    this->setAttribute(Qt::WA_DeleteOnClose);

    const QString appName = QStringLiteral("Dicom Viewer");
    const QString supportEmail = QStringLiteral("vectorai315@gmail.com");
    const QString version = QStringLiteral("1.0");

    setWindowTitle(tr("About %1").arg(appName));

    const QString aboutHtml = QStringLiteral(
        "<h2 style=\"margin-bottom:24px\">%1</h2>"
        "<p>Dicom viewer has 2D/3D/MPR functions.</p>"
        "<p>Support email: <a href=\"mailto:%2\">%2</a></p>"
        "<p>Version %3</p>"
    ).arg(appName, supportEmail, version);

#ifdef DICOMVIEWER_LITE
    m_liteAboutTextLabel->setText(aboutHtml);
    m_liteAboutTextLabel->setOpenExternalLinks(true);
    m_stackedWidget->setCurrentIndex(1);
#elif defined DICOMVIEWER_CE
    int index = m_stackedWidget->addWidget(new QCeAboutContent());
    m_stackedWidget->setCurrentIndex(index);
#else
    m_aboutTextLabel->setText(aboutHtml);
    m_aboutTextLabel->setOpenExternalLinks(true);
    m_stackedWidget->setCurrentIndex(0);
#endif

    m_crashButton = m_buttonBox->addButton(tr("Crash test"), QDialogButtonBox::ActionRole);
    m_crashButton->setAutoDefault(false);
    connect(m_crashButton, &QPushButton::clicked, this, &QAboutDialog::crash);

    QPushButton *closeButton = m_buttonBox->button(QDialogButtonBox::Close);
    connect(closeButton, &QPushButton::pressed, this, &QAboutDialog::onCloseButtonPressed);
    connect(closeButton, &QPushButton::released, this, &QAboutDialog::onCloseButtonReleased);

    m_crashButton->hide();  
}

QAboutDialog::~QAboutDialog()
{
}

void QAboutDialog::reject()
{
    if (m_dontClose)
    {
        
        m_dontClose = false;
    }
    else
    {
        QDialog::reject();
    }
}

void QAboutDialog::crash()
{
    QMessageBox confirmCrash(QMessageBox::Warning, tr("Crash test"), tr("Are you sure you want to crash %1 on purpose?").arg(ApplicationNameString));
    confirmCrash.addButton(QMessageBox::Yes);
    confirmCrash.addButton(QMessageBox::No);

    if (confirmCrash.exec() == QMessageBox::Yes)
    {
        int *nowhere;
        nowhere = nullptr;
        *nowhere = 1;
    }
}

void QAboutDialog::onCloseButtonPressed()
{
    m_longClickStart = QDateTime::currentMSecsSinceEpoch();
}

void QAboutDialog::onCloseButtonReleased()
{
    static constexpr qint64 MillisecondsToShowCrash = 5000;

    if ((QDateTime::currentMSecsSinceEpoch() - m_longClickStart) > MillisecondsToShowCrash)
    {
        m_crashButton->show();
        m_dontClose = true;
    }
}

}
