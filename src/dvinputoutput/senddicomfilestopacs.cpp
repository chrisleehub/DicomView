#include "senddicomfilestopacs.h"

#include <cstring>
#include <diutil.h>
#include <dcfilefo.h>
#include <assoc.h>
#include <dctagkey.h>
#include <dcdeftag.h>

#include <QDir>
#include <QSet>

#include "logging.h"
#include "image.h"
#include "pacsconnection.h"
#include "pacsrequeststatus.h"
#include "inputoutputsettings.h"

namespace dview {

SendDICOMFilesToPACS::SendDICOMFilesToPACS(PacsDevice pacsDevice)
 : DIMSECService()
{
    m_pacs = pacsDevice;
    m_abortIsRequested = false;

    this->setUpAsCStore();
}

PacsDevice SendDICOMFilesToPACS::getPacs()
{
    return m_pacs;
}

PACSRequestStatus::SendRequestStatus SendDICOMFilesToPACS::send(QList<Image*> imageListToSend)
{
    QScopedPointer<PACSConnection> pacsConnection(createPACSConnection(m_pacs));
    
    if (!pacsConnection->connectToPACS(PACSConnection::SendDICOMFiles))
    {
        ERROR_LOG(" S'ha produit un error al intentar connectar al PACS per fer un send. AE Title: " + m_pacs.getAETitle());
        return PACSRequestStatus::SendCanNotConnectToPACS;
    }

    removeDuplicateFiles(imageListToSend);
    initialitzeDICOMFilesCounters(imageListToSend.count());

    foreach (Image *imageToStore, imageListToSend)
    {
        if (m_abortIsRequested)
        {
            break;
        }

        INFO_LOG(QString("S'enviara al PACS %1 el fitxer %2").arg(m_pacs.getAETitle(), imageToStore->getPath()));
        if (storeSCU(pacsConnection->getConnection(), qPrintable(imageToStore->getPath())))
        {
            emit DICOMFileSent(imageToStore, getNumberOfDICOMFilesSentSuccesfully() + this->getNumberOfDICOMFilesSentWarning());
        }
        else if (m_lastOFCondition == DIMSE_SENDFAILED)
        {
            
            break;
        }
    }

    pacsConnection->disconnect();

    return getStatusStoreSCU();
}

void SendDICOMFilesToPACS::requestCancel()
{
    m_abortIsRequested = true;
    INFO_LOG("Ens han demanat cancel·lar l'enviament dels fitxers al PACS");
}

PACSConnection* SendDICOMFilesToPACS::createPACSConnection(const PacsDevice &pacsDevice) const
{
    return new PACSConnection(pacsDevice);
}

void SendDICOMFilesToPACS::removeDuplicateFiles(QList<Image*> &imageList) const
{
    QSet<QString> paths;
    QMutableListIterator<Image*> it(imageList);

    while (it.hasNext())
    {
        Image *image = it.next();

        if (paths.contains(image->getPath()))
        {
            it.remove();
        }
        else
        {
            paths.insert(image->getPath());
        }
    }
}

void SendDICOMFilesToPACS::initialitzeDICOMFilesCounters(int numberOfDICOMFilesToSend)
{
    
    m_numberOfDICOMFilesSentSuccessfully = 0;
    m_numberOfDICOMFilesSentWithWarning = 0;
    m_numberOfDICOMFilesToSend = numberOfDICOMFilesToSend;
}









bool SendDICOMFilesToPACS::storeSCU(T_ASC_Association *association, QString filepathToStore)
{
    DIC_US msgId = association->nextMsgID++;
    T_ASC_PresentationContextID presentationContextID;
    T_DIMSE_C_StoreRQ request;
    T_DIMSE_C_StoreRSP response;
    DIC_UI sopClass;
    DIC_UI sopInstance;
    DcmDataset *statusDetail = NULL;
    DcmFileFormat dcmff;

    m_lastOFCondition = dcmff.loadFile(qPrintable(QDir::toNativeSeparators(filepathToStore)));

    
    if (m_lastOFCondition.bad())
    {
        ERROR_LOG("No s'ha pogut obrir el fitxer " + filepathToStore);
        return false;
    }
    
    if (!DU_findSOPClassAndInstanceInDataSet(dcmff.getDataset(), sopClass, sizeof(sopClass), sopInstance, sizeof(sopInstance), OFFalse))
    {
        ERROR_LOG("No s'ha pogut obtenir el SOPClass i SOPInstance del fitxer " + filepathToStore);
        return false;
    }

    
    DcmXfer filexfer(dcmff.getDataset()->getOriginalXfer());

    
    if (filexfer.getXfer() != EXS_Unknown)
    {
        presentationContextID = ASC_findAcceptedPresentationContextID(association, sopClass, filexfer.getXferID());
    }
    else
    {
        presentationContextID = ASC_findAcceptedPresentationContextID(association, sopClass);
    }

    if (presentationContextID == 0)
    {
        
        const char *modalityName = dcmSOPClassUIDToModality(sopClass);

        if (!modalityName)
        {
            modalityName = dcmFindNameOfUID(sopClass);
        }

        if (!modalityName)
        {
            modalityName = "unknown SOP class";
        }

        ERROR_LOG("No s'ha trobat un presentation context vàlid en la connexió per la modalitat : " + QString(modalityName)
                   + " amb la SOPClass " + QString(sopClass) + " pel fitxer " + filepathToStore);

        return false;
    }
    else
    {
        
        memset(&request, 0, sizeof(request));
        request.MessageID = msgId;
        strcpy(request.AffectedSOPClassUID, sopClass);
        strcpy(request.AffectedSOPInstanceUID, sopInstance);
        request.DataSetType = DIMSE_DATASET_PRESENT;
        request.Priority = DIMSE_PRIORITY_LOW;

        m_lastOFCondition = DIMSE_storeUser(association, presentationContextID, &request, NULL               , dcmff.getDataset(),
                                            NULL                  , NULL               , DIMSE_NONBLOCKING,
                                            Settings().getValue(InputOutputSettings::PACSConnectionTimeout).toInt(), &response, &statusDetail,
                                            NULL                             , static_cast<long>(OFStandard::getFileSize(qPrintable(filepathToStore))));

        if (m_lastOFCondition.bad())
        {
            ERROR_LOG("S'ha produit un error al fer el store de la imatge " + filepathToStore + ", descripció de l'error" + QString(m_lastOFCondition.text()));
        }

        processResponseFromStoreSCP(response.DimseStatus, filepathToStore);
        processServiceClassProviderResponseStatus(response.DimseStatus, statusDetail);

        if (statusDetail != NULL)
        {
            delete statusDetail;
        }

        return m_lastOFCondition.good() && response.DimseStatus == STATUS_Success;
    }
}

void SendDICOMFilesToPACS::processResponseFromStoreSCP(unsigned int dimseStatusCode, QString filePathDicomObjectStoredFailed)
{
    QString messageErrorLog = "No s'ha pogut enviar el fitxer " + filePathDicomObjectStoredFailed + ", descripció error rebuda";

    
    

    
    
    

    if (dimseStatusCode == STATUS_Success)
    {
        
        m_numberOfDICOMFilesSentSuccessfully++;
        return;
    }

    switch (dimseStatusCode)
    {
        case STATUS_STORE_Refused_OutOfResources:
            
        case STATUS_STORE_Refused_SOPClassNotSupported:
            
        case STATUS_STORE_Error_DataSetDoesNotMatchSOPClass:
            
        case STATUS_STORE_Error_CannotUnderstand:
            
            ERROR_LOG(messageErrorLog + QString(DU_cstoreStatusString(dimseStatusCode)));
            break;
        
        
        
        case STATUS_STORE_Warning_CoercionOfDataElements:
            
        case STATUS_STORE_Warning_DataSetDoesNotMatchSOPClass:
            
        case STATUS_STORE_Warning_ElementsDiscarded:
            
            ERROR_LOG(messageErrorLog + QString(DU_cstoreStatusString(dimseStatusCode)));
            m_numberOfDICOMFilesSentWithWarning++;
            break;
        
        default:
            
            ERROR_LOG(messageErrorLog + QString(DU_cstoreStatusString(dimseStatusCode)));
            break;
    }
}

PACSRequestStatus::SendRequestStatus SendDICOMFilesToPACS::getStatusStoreSCU()
{
    
    
    
    

    if (m_abortIsRequested)
    {
        INFO_LOG("S'ha abortat l'enviament d'imatges al PACS");
        return PACSRequestStatus::SendCancelled;
    }
    else if (m_lastOFCondition == DIMSE_SENDFAILED)
    {
        ERROR_LOG("S'ha perdut la connexio amb el PACS mentre s'enviaven els fitxers");
        return PACSRequestStatus::SendPACSConnectionBroken;
    }
    else if (getNumberOfDICOMFilesSentSuccesfully() == 0)
    {
        
        ERROR_LOG("Ha fallat l'enviament de tots els fitxers al PACS");
        return PACSRequestStatus::SendAllDICOMFilesFailed;
    }
    else if (getNumberOfDICOMFilesSentFailed() > 0)
    {
        
        ERROR_LOG(QString("L'enviament al PACS de %1 de %2 fitxers ha fallat")
                     .arg(QString().setNum(getNumberOfDICOMFilesSentFailed()), QString().setNum(m_numberOfDICOMFilesToSend)));
        return PACSRequestStatus::SendSomeDICOMFilesFailed;
    }
    else if (getNumberOfDICOMFilesSentWarning() > 0)
    {
        
        WARN_LOG(QString("En l'enviament de %1 de %2 fitxers s'ha rebut un warning")
                    .arg(QString().setNum(getNumberOfDICOMFilesSentWarning()), QString().setNum(m_numberOfDICOMFilesToSend)));
        return PACSRequestStatus::SendWarningForSomeImages;
    }

    INFO_LOG("Totes els fitxers s'han enviat al PACS correctament");

    return PACSRequestStatus::SendOk;
}

int SendDICOMFilesToPACS::getNumberOfDICOMFilesSentSuccesfully()
{
    return m_numberOfDICOMFilesSentSuccessfully;
}

int SendDICOMFilesToPACS::getNumberOfDICOMFilesSentFailed()
{
    return m_numberOfDICOMFilesToSend - m_numberOfDICOMFilesSentSuccessfully - m_numberOfDICOMFilesSentWithWarning;
}

int SendDICOMFilesToPACS::getNumberOfDICOMFilesSentWarning()
{
    return m_numberOfDICOMFilesSentWithWarning;
}

}
