#include "qreleasenotes.h"

#include "coresettings.h"
#include "logging.h"

#include <QCloseEvent>
#include <QUrl>

namespace dview {

QReleaseNotes::QReleaseNotes(QWidget *parent)
 : QWidget(parent)
{
    setupUi(this);
    this->setAttribute(Qt::WA_DeleteOnClose);

    
    connect(m_closePushButton, SIGNAL(clicked()), this, SLOT(close()));

    
    setWindowModality(Qt::ApplicationModal);

    m_textBrowser->setContextMenuPolicy(Qt::NoContextMenu);
}

QReleaseNotes::~QReleaseNotes()
{
}

bool QReleaseNotes::isDontShowAnymoreChecked()
{
    return m_dontShowCheckBox->isChecked();
}

void QReleaseNotes::setDontShowVisible(bool visible)
{
    m_dontShowCheckBox->setVisible(visible);
}

void QReleaseNotes::showIfUrlLoadsSuccessfully(const QUrl &url)
{
    connect(m_textBrowser, &QTextBrowser::sourceChanged, this, &QReleaseNotes::loadFinished);
    m_textBrowser->setSource(url);
}

void QReleaseNotes::closeEvent(QCloseEvent *event)
{
    Settings settings;
    
    if (isDontShowAnymoreChecked())
    {
        
        settings.setValue(CoreSettings::NeverShowNewVersionReleaseNotes, true);
    }
    
    event->accept();
}

void QReleaseNotes::loadFinished()
{
    
    disconnect(m_textBrowser, &QTextBrowser::sourceChanged, this, &QReleaseNotes::loadFinished);

    m_textBrowser->clearHistory();
    show();
}

} 
