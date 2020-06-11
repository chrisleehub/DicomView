#ifndef DVIEWECHOTOPACS_H
#define DVIEWECHOTOPACS_H

class OFCondition;

namespace dview {

class PacsDevice;
class PACSConnection;

 
                                                      
   
class EchoToPACS {
public:
    enum EchoRequestStatus { EchoOk, EchoCanNotConnectToPACS, EchoFailed };

    EchoToPACS();

    
    bool echo(PacsDevice pacsDevice);

    
    EchoToPACS::EchoRequestStatus getLastError();

protected:
    virtual bool connectToPACS(PACSConnection *pacsConnection);
    virtual OFCondition echoToPACS(PACSConnection *pacsConnection);
    virtual void disconnectFromPACS(PACSConnection *pacsConnection);

private:
    EchoToPACS::EchoRequestStatus m_lastError;

};

}

#endif
