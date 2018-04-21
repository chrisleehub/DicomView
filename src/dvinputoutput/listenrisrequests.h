
#ifndef DVIEWLISTENRISREQUESTS_H
#define DVIEWLISTENRISREQUESTS_H

#include <QObject>

#include "dicommask.h"

class QTcpServer;

namespace dview {

 
                                                                                                                                   
   
class ListenRISRequests : public QObject {
Q_OBJECT
public:
    enum ListenRISRequestsError { RisPortInUse, UnknownNetworkError };

    ListenRISRequests();

public slots:
    
    void listen();

    
    void stopListen();

signals:
    
    void requestRetrieveStudy(DicomMask mask);

    
    void errorListening(ListenRISRequests::ListenRISRequestsError);

private slots:
    void newRISRequest();

private:
    
    void processRequest(QString risRequestData);

    
    void networkError(QTcpServer *tcpRISServer);

private:
    
    static const int TimeOutToReadData;

    QTcpServer *m_tcpRISServer;
};

}

#endif
