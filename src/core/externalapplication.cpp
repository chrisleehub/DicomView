#include "externalapplication.h"

#include "logging.h"

#include <QDesktopServices>
#include <QProcess>
#include <QUrl>

namespace dview {


ExternalApplication::ExternalApplication(QString name, QString url, ExternalApplicationType type)
{
    this->setName(name);
    this->setUrl(url);
    this->setType(type);
}

ExternalApplication::~ExternalApplication()
{

}

void ExternalApplication::setName(QString name)
{
    m_name = name;
}

void ExternalApplication::setUrl(QString url)
{
    m_url = url;
}

void ExternalApplication::setType(ExternalApplicationType type)
{
    m_type = type;
}

QString ExternalApplication::getName() const
{
    return m_name;
}

QString ExternalApplication::getUrl() const
{
    return m_url;
}

ExternalApplication::ExternalApplicationType ExternalApplication::getType() const
{
    return m_type;
}

QString ExternalApplication::getReplacedUrl(const QHash<QString,QString> &replacements) const
{
    if (m_url.isNull()) 
    {
        return QString();
    }

    QString replacedUrl;
    int begin = 0;
    while(true) 
    {
        int fieldStart = m_url.indexOf("{%", begin);
        if (fieldStart < 0) 
        {
            break;
        }
        replacedUrl += m_url.midRef(begin, fieldStart-begin); 
        fieldStart += 2; 

        int fieldEnd = m_url.indexOf("%}", fieldStart);
        if (fieldEnd < 0) 
        {
            break;
        }

        const QString &fieldName = m_url.mid(fieldStart, fieldEnd-fieldStart);
        if (this->getType() == ExternalApplicationType::Url)
        {
            replacedUrl += QUrl::toPercentEncoding(replacements[fieldName]);
        }
        else
        {
            replacedUrl += replacements[fieldName];
        }
        fieldEnd += 2; 
        begin = fieldEnd;
    }
    replacedUrl += m_url.midRef(begin);
    return replacedUrl;
}

bool ExternalApplication::launch(const QHash<QString,QString> &replacements) const
{
    bool success = false;
    const QString& replacedUrl = this->getReplacedUrl(replacements);
    if (this->getType() == Url)
    {
        INFO_LOG("Opening URL " + replacedUrl);
        const QUrl& url = QUrl(replacedUrl);
        success = QDesktopServices::openUrl(url);
    }
    else if (this->getType() == Command)
    {
        if (success = QProcess::startDetached(replacedUrl)) 
        {
            INFO_LOG("Running command " + replacedUrl);
        }
        else
        {
            ERROR_LOG("Command " + replacedUrl + " could not be started.");
        }
    }
    return success;
}

}
