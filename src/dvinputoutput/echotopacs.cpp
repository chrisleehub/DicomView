#include "echotopacs.h"

#include <dimse.h>
#include <ofcond.h>
#include <assoc.h>

#include "pacsdevice.h"
#include "pacsconnection.h"
#include "logging.h"

namespace dview {
EchoToPACS::EchoToPACS()
{
    m_lastError = EchoFailed;
}

bool EchoToPACS::echo(PacsDevice pacsDevice)
{
    PACSConnection pacsConnection(pacsDevice);

    
    if (connectToPACS(&pacsConnection))
    {
        
        OFCondition condition = echoToPACS(&pacsConnection);
        
        
        disconnectFromPACS(&pacsConnection);
        
        if (condition.good())
        {
            m_lastError = EchoOk;
        }
        else
        {
            ERROR_LOG("Doing echo to " + pacsDevice.getAETitle() + " does not respond correctly. Error description: " + condition.text());
            m_lastError = EchoFailed;
        }
    }
    else
    {
        INFO_LOG("Doing echo to " + pacsDevice.getAETitle() + " does not respond.");
        m_lastError = EchoCanNotConnectToPACS;
    }

    return m_lastError == EchoOk;
}

EchoToPACS::EchoRequestStatus EchoToPACS::getLastError()
{
    return m_lastError;
}

bool EchoToPACS::connectToPACS(PACSConnection *pacsConnection)
{
    return pacsConnection->connectToPACS(PACSConnection::Echo);
}

OFCondition EchoToPACS::echoToPACS(PACSConnection *pacsConnection)
{
    
    DIC_US id = pacsConnection->getConnection()->nextMsgID++;
    
    DIC_US status;
    DcmDataset *dcmDataset = NULL;

    OFCondition condition = DIMSE_echoUser(pacsConnection->getConnection(), id, DIMSE_BLOCKING, 0, &status, &dcmDataset);

    
    delete dcmDataset;
    
    return condition;
}

void EchoToPACS::disconnectFromPACS(PACSConnection *pacsConnection)
{
    pacsConnection->disconnect();
}

}
