#include "querypacs.h"

#include <cstring>
#include <dimse.h>
#include <ofcond.h>
#include <diutil.h>
#include <dcsequen.h>

#include "pacsconnection.h"
#include "image.h"
#include "study.h"
#include "series.h"
#include "patient.h"
#include "createinformationmodelobject.h"
#include "dicomtagreader.h"
#include "logging.h"
#include "inputoutputsettings.h"
#include "dicommasktodcmdataset.h"

namespace dview {


static const char *FindStudyAbstractSyntax = UID_FINDStudyRootQueryRetrieveInformationModel;

QueryPacs::QueryPacs(PacsDevice pacsDevice)
 : DIMSECService()
{
    m_pacsDevice = pacsDevice;
    m_pacsConnection = NULL;
    m_resultsDICOMSource.addRetrievePACS(pacsDevice);

    m_patientStudyListGot = false;
    m_seriesListGot = false;
    m_imageListGot = false;

    this->setUpAsCFind();
}

QueryPacs::~QueryPacs()
{
    
    if (!m_patientStudyListGot)
    {
        foreach(Patient *patient, m_patientStudyList)
        {
            qDeleteAll(patient->getStudies());
            delete patient;
        }
    }

    if (!m_seriesListGot)
    {
        qDeleteAll(m_seriesList);
    }

    if (!m_imageListGot)
    {
        qDeleteAll(m_imageList);
    }
}

void QueryPacs::foundMatchCallback(void *callbackData, T_DIMSE_C_FindRQ *request, int responseCount, T_DIMSE_C_FindRSP *rsp,
    DcmDataset *responseIdentifiers)
{
    Q_UNUSED(rsp);
    Q_UNUSED(responseCount);

    QueryPacs *queryPacsCaller = (QueryPacs*)callbackData;

    if (queryPacsCaller->m_cancelQuery)
    {
        
        
        
        
        
        if (!queryPacsCaller->m_cancelRequestSent)
        {
            queryPacsCaller->cancelQuery(request);
            queryPacsCaller->m_cancelRequestSent = true;
        }
    }
    else
    {
        DICOMTagReader *dicomTagReader = new DICOMTagReader("", responseIdentifiers);
        QString queryRetrieveLevel = dicomTagReader->getValueAttributeAsQString(DICOMQueryRetrieveLevel);

        if (queryRetrieveLevel == "STUDY")
        {
            
            queryPacsCaller->addPatientStudy(dicomTagReader);
        }
        else if (queryRetrieveLevel == "SERIES")
        {
            
            queryPacsCaller->addPatientStudy(dicomTagReader);
            queryPacsCaller->addSeries(dicomTagReader);
        }
        else if (queryRetrieveLevel == "IMAGE")
        {
            
            queryPacsCaller->addPatientStudy(dicomTagReader);
            queryPacsCaller->addSeries(dicomTagReader);
            queryPacsCaller->addImage(dicomTagReader);
        }
    }
}

PACSRequestStatus::QueryRequestStatus QueryPacs::query()
{
    m_pacsConnection = new PACSConnection(m_pacsDevice);
    T_DIMSE_C_FindRQ findRequest;
    T_DIMSE_C_FindRSP findResponse;
    int responseCount = 0;

    if (!m_pacsConnection->connectToPACS(PACSConnection::Query))
    {
        ERROR_LOG("S'ha produit un error al intentar connectar al PACS per fer query. AE Title: " + m_pacsDevice.getAETitle());
        delete m_pacsConnection;
        return PACSRequestStatus::QueryCanNotConnectToPACS;
    }

    
    m_presId = ASC_findAcceptedPresentationContextID(m_pacsConnection->getConnection(), FindStudyAbstractSyntax);
    if (m_presId == 0)
    {
        ERROR_LOG("El PACS no ha acceptat el nivell de cerca d'estudis FINDStudyRootQueryRetrieveInformationModel");
        delete m_pacsConnection;
        return PACSRequestStatus::QueryFailedOrRefused;
    }

    
    memset(&findRequest, 0, sizeof(findRequest));
    findRequest.MessageID = m_pacsConnection->getConnection()->nextMsgID;
    strcpy(findRequest.AffectedSOPClassUID, FindStudyAbstractSyntax);
    findRequest.DataSetType = DIMSE_DATASET_PRESENT;

    DcmDataset *statusDetail = NULL;
    DcmDataset *dcmDatasetToQuery = DicomMaskToDcmDataset().getDicomMaskAsDcmDataset(m_dicomMask);
    
    OFCondition condition = DIMSE_findUser(m_pacsConnection->getConnection(), m_presId, &findRequest, dcmDatasetToQuery,  responseCount, foundMatchCallback, this, DIMSE_NONBLOCKING,
                                           Settings().getValue(InputOutputSettings::PACSConnectionTimeout).toInt(), &findResponse, &statusDetail);

    m_pacsConnection->disconnect();

    if (!condition.good())
    {
        ERROR_LOG(QString("Error al fer una consulta al PACS %1, descripcio error: %2").arg(m_pacsDevice.getAETitle(), condition.text()));
    }

    PACSRequestStatus::QueryRequestStatus queryRequestStatus = getDIMSEStatusCodeAsQueryRequestStatus(findResponse.DimseStatus);
    processServiceClassProviderResponseStatus(findResponse.DimseStatus, statusDetail);
    
    
    if (statusDetail != NULL)
    {
        delete statusDetail;
    }
    delete dcmDatasetToQuery;
    delete m_pacsConnection;

    return queryRequestStatus;
}

PACSRequestStatus::QueryRequestStatus QueryPacs::query(const DicomMask &mask)
{
    m_cancelQuery = false;
    m_cancelRequestSent = false;

    m_dicomMask = mask;

    return query();
}

void QueryPacs::cancelQuery()
{
    
    
    m_cancelQuery = true;
}

void QueryPacs::cancelQuery(T_DIMSE_C_FindRQ *request)
{
    INFO_LOG(QString("Demanem cancel.lar al PACS %1 l'actual query").arg(m_pacsDevice.getAETitle()));

    
    OFCondition cond = DIMSE_sendCancelRequest(m_pacsConnection->getConnection(), m_presId, request->MessageID);
    if (cond.bad())
    {
        ERROR_LOG("S'ha produit el seguent error al cancel.lar la query: " + QString(cond.text()));
        INFO_LOG(QString("Aborto la connexio amb el PACS %1").arg(m_pacsDevice.getAETitle()));

        
        ASC_abortAssociation(m_pacsConnection->getConnection());
    }
}

void QueryPacs::addPatientStudy(DICOMTagReader *dicomTagReader)
{
    Patient *patient = CreateInformationModelObject::createPatient(dicomTagReader);
    Study *study = CreateInformationModelObject::createStudy(dicomTagReader);
    study->setInstitutionName(m_pacsDevice.getInstitution());
    study->setDICOMSource(m_resultsDICOMSource);

    patient->addStudy(study);
    m_patientStudyList.append(patient);
}

void QueryPacs::addSeries(DICOMTagReader *dicomTagReader)
{
    Series *series = CreateInformationModelObject::createSeries(dicomTagReader);
    series->setDICOMSource(m_resultsDICOMSource);

    
    
    m_seriesList.append(series);
}

void QueryPacs::addImage(DICOMTagReader *dicomTagReader)
{
    Image *image = CreateInformationModelObject::createImage(dicomTagReader);
    image->setDICOMSource(m_resultsDICOMSource);

    m_imageList.append(image);
}

QList<Patient*> QueryPacs::getQueryResultsAsPatientStudyList()
{
    m_patientStudyListGot = true;
    return m_patientStudyList;
}

QList<Series*> QueryPacs::getQueryResultsAsSeriesList()
{
    m_seriesListGot = true;
    return m_seriesList;
}

QList<Image*> QueryPacs::getQueryResultsAsImageList()
{
    m_imageListGot = true;
    return m_imageList;
}

PACSRequestStatus::QueryRequestStatus QueryPacs::getDIMSEStatusCodeAsQueryRequestStatus(unsigned int dimseStatusCode)
{
    
    

    if (dimseStatusCode == STATUS_Success)
    {
        return PACSRequestStatus::QueryOk;
    }

    PACSRequestStatus::QueryRequestStatus queryRequestStatus;

    switch (dimseStatusCode)
    {
        case STATUS_FIND_Refused_OutOfResources:
        case STATUS_FIND_Failed_IdentifierDoesNotMatchSOPClass:
        case STATUS_FIND_Failed_UnableToProcess:
            queryRequestStatus = PACSRequestStatus::QueryFailedOrRefused;
            break;

        case STATUS_FIND_Cancel_MatchingTerminatedDueToCancelRequest:
            
            queryRequestStatus = PACSRequestStatus::QueryCancelled;
            break;

        default:
            queryRequestStatus = PACSRequestStatus::QueryUnknowStatus;
            break;
    }

    return queryRequestStatus;
}

}
