#ifndef DVIEWRISREQUESTWRAPPER_H
#define DVIEWRISREQUESTWRAPPER_H

#include <QString>

namespace dview {

 
                                                                                                                     
                                                                       
                                                                                                                             
                                                                                                                     
                             
   
class RISRequestWrapper {

public:
    
    void sendRequestToLocalDicomViewer(QString accessionNumber);

private:
    
    
    QString getXmlPier(QString accessionNumber);

    
    void errorConnecting(int port, QString errorDescription);

    
    void errorWriting(QString errorDescription);

    
    void errorClosing(QString errorDescription);
};

}

#endif
