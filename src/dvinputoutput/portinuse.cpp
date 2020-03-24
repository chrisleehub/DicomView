#include "portinuse.h"
#include "portinusebyanotherapplication.h"

#include <QTcpServer>

#include "logging.h"

namespace dview {

PortInUse::PortInUse()
{
    m_status = PortInUse::PortUnknownStatus;
    m_errorString = QObject::tr("No port checked yet");
}

PortInUse::~PortInUse()
{
}

bool PortInUse::isPortInUse(int port)
{
    bool portInUse;
    QAbstractSocket::SocketError serverError;
    QString errorString;

    portInUse = !isPortAvailable(port, serverError, errorString);

    if (!portInUse)
    {
        m_status = PortInUse::PortIsAvailable;
    }
    else if (serverError == QAbstractSocket::AddressInUseError)
    {
        m_status = PortInUse::PortIsInUse;
    }
    else
    {
        
        ERROR_LOG("No s'ha pogut comprovat correctament si el port " + QString().setNum(port) + " està en ús, per error: " + errorString);
        m_errorString = errorString;
        m_status = PortInUse::PortCheckError;
    }

    m_lastPortChecked = port;
    return portInUse;
}

PortInUse::PortInUseOwner PortInUse::getOwner()
{
    PortInUse::PortInUseOwner owner = PortInUse::PortUsedByUnknown;

    
    if (m_status == PortInUse::PortIsInUse)
    {
        
        PortInUseByAnotherApplication *portInUse = createPortInUseByAnotherApplication();
        bool error;
        bool inUse = portInUse->isPortInUseByAnotherApplication(m_lastPortChecked, error);
        if (!error)
        {
            if (inUse)
            {
                
                owner = PortInUse::PortUsedByOther;
            }
            else
            {
                
                owner = PortInUse::PortUsedByDicomViewer;
            }
        }

        delete portInUse;
    }

    return owner;
}

bool PortInUse::isPortAvailable(int port, QAbstractSocket::SocketError &serverError, QString &errorString)
{
    QTcpServer tcpServer;
    bool result;

    
    result = tcpServer.listen(QHostAddress::Any, port);
    serverError = tcpServer.serverError();
    errorString = tcpServer.errorString();

    tcpServer.close();

    return result;
}

PortInUse::PortInUseStatus PortInUse::getStatus()
{
    return m_status;
}

QString PortInUse::getErrorString()
{
    return m_errorString;
}

dview::PortInUseByAnotherApplication* PortInUse::createPortInUseByAnotherApplication()
{
    return PortInUseByAnotherApplication::newInstance();
}

} 
