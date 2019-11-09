#ifndef DVIEWPORTINUSE_H
#define DVIEWPORTINUSE_H

#include <QString>
#include <QAbstractSocket>

namespace dview {

class PortInUseByAnotherApplication;

 
                                                              
   
class PortInUse {
public:
    enum PortInUseStatus { PortIsAvailable, PortIsInUse, PortCheckError, PortUnknownStatus };
    enum PortInUseOwner { PortUsedByUnknown, PortUsedByDicomViewer, PortUsedByOther };

    PortInUse();
    virtual ~PortInUse();

    
    bool isPortInUse(int port);

    
    PortInUse::PortInUseOwner getOwner();

    
    PortInUse::PortInUseStatus getStatus();

    
    QString getErrorString();

protected:
    
    
    
    virtual bool isPortAvailable(int port, QAbstractSocket::SocketError &serverError, QString &errorString);
    
    virtual PortInUseByAnotherApplication* createPortInUseByAnotherApplication();

protected:
    
    int m_lastPortChecked;
    
    PortInUse::PortInUseStatus m_status;
    
    QString m_errorString;

};

}  

#endif
