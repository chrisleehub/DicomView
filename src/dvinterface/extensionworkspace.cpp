#include "extensionworkspace.h"

#include "logging.h"

#include <QFile>
#include <QTextStream>

namespace dview {

ExtensionWorkspace::ExtensionWorkspace(QWidget *parent)
 : QTabWidget(parent)
{
    
    setTabsClosable(true);

    
    setDocumentMode(true);

    this->setDarkBackgroundColorEnabled(true);

    createConnections();
}

ExtensionWorkspace::~ExtensionWorkspace()
{
}

void ExtensionWorkspace::createConnections()
{
    connect(this, SIGNAL(tabCloseRequested(int)), SLOT(closeApplicationByTabIndex(int)));
}

void ExtensionWorkspace::setDarkBackgroundColorEnabled(bool enabled)
{
    if (enabled)
    {
        QFile file(":css/mainwindowbackground.css");

        if (file.open(QFile::ReadOnly | QFile::Text))
        {
            QTextStream textStream(&file);
            this->setStyleSheet(textStream.readAll());
            file.close();
        }
    }
    else
    {
        this->setStyleSheet("");
    }
}

void ExtensionWorkspace::addApplication(QWidget *application, QString caption, const QString &extensionIdentifier)
{
    INFO_LOG("Afegim l'extensió: " + caption + " al workspace");
    this->addTab(application, caption);
    this->setCurrentIndex(this->indexOf(application));
    
    m_activeExtensions.insert(application, extensionIdentifier);

    this->setDarkBackgroundColorEnabled(false);
}

void ExtensionWorkspace::removeApplication(QWidget *application)
{
    if (application)
    {
        INFO_LOG("Tancant extensió: " + application->objectName());
        this->removeTab(this->indexOf(application));
        
        m_activeExtensions.remove(application);

        if (m_activeExtensions.count() <= 0)
        {
            this->setDarkBackgroundColorEnabled(true);
        }
        
        delete application;
    }
    else
    {
        DEBUG_LOG("S'ha donat una widget nul per eliminar");
    }
}

void ExtensionWorkspace::killThemAll()
{
    int numberOfExtensions = this->count();
    for (int i = numberOfExtensions - 1; i >= 0; i--)
    {
        QWidget *currentExtension = this->widget(i);
        removeApplication(currentExtension);
    }
}

QMap<QWidget *, QString> ExtensionWorkspace::getActiveExtensions() const
{
    return m_activeExtensions;
}

void ExtensionWorkspace::closeCurrentApplication()
{
    QWidget *w = this->currentWidget();
    removeApplication(w);
}

void ExtensionWorkspace::closeApplicationByTabIndex(int index)
{
    removeApplication(this->widget(index));
}

};  
