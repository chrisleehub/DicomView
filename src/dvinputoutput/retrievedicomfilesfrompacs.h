#ifndef RETRIEVEDICOMFILESFROMPACS_H
#define RETRIEVEDICOMFILESFROMPACS_H

#include <QObject>
#include <ofcond.h>
#include <assoc.h>

#include "pacsdevice.h"
#include "pacsrequeststatus.h"
#include "dimsecservice.h"

struct T_DIMSE_C_MoveRQ;
struct T_DIMSE_C_MoveRSP;
struct T_DIMSE_C_StoreRQ;
struct T_DIMSE_StoreProgress;
struct T_DIMSE_C_StoreRSP;
struct T_DIMSE_Message;

class DcmDataset;
class DcmFileFormat;

namespace dview {

class DicomMask;
class DICOMTagReader;
class PACSConnection;

 
                                                                                              
   
class RetrieveDICOMFilesFromPACS : public QObject, public DIMSECService {
Q_OBJECT
public:
    RetrieveDICOMFilesFromPACS(PacsDevice pacs);

    
    PACSRequestStatus::RetrieveRequestStatus retrieve(const QString &studyInstanceUID, const QString &seriesInstanceUID = "", const QString &sopInstanceUID = "");

    
    
    
    void requestCancel();

    
    int getNumberOfDICOMFilesRetrieved();

signals:
    
    void DICOMFileRetrieved(DICOMTagReader *dicomTagReader, int numberOfImagesRetrieved);

private:
    
    OFCondition acceptSubAssociation(T_ASC_Network *associationNetwork, T_ASC_Association **association);

    
    OFCondition echoSCP(T_ASC_Association *association, T_DIMSE_Message *dimseMessage, T_ASC_PresentationContextID presentationContextID);

    
    OFCondition storeSCP(T_ASC_Association *association, T_DIMSE_Message *messagge, T_ASC_PresentationContextID presentationContextID);

    
    OFCondition subOperationSCP(T_ASC_Association **subAssociation);

    
    OFCondition save(DcmFileFormat *fileRetrieved, QString dicomFileAbsolutePath);

    
    
    QString getAbsoluteFilePathCompositeInstance(DcmDataset *imageDataset, QString fileName);

    
    DcmDataset* getDcmDatasetOfImagesToRetrieve(const QString &studyInstanceUID, const QString &seriesInstanceUID, const QString &sopInstanceUID);

    
    T_DIMSE_C_MoveRQ getConfiguredMoveRequest(T_ASC_Association *association);

    
    PACSRequestStatus::RetrieveRequestStatus getDIMSEStatusCodeAsRetrieveRequestStatus(unsigned int dimseStatusCode);

    
    static void moveCallback(void *callbackData, T_DIMSE_C_MoveRQ *moveRequest, int responseCount, T_DIMSE_C_MoveRSP *moveResponse);

    
    static void storeSCPCallback(void *callbackData, T_DIMSE_StoreProgress *progress, T_DIMSE_C_StoreRQ *storeRequest, char *imageFileName,
                                 DcmDataset **imageDataSet, T_DIMSE_C_StoreRSP *storeResponse, DcmDataset **statusDetail);

    
    static void subOperationCallback(void *subOperationCallbackData, T_ASC_Network *associationNetwork, T_ASC_Association **subAssociation);

private:
    struct StoreSCPCallbackData
    {
        DcmFileFormat *dcmFileFormat;
        RetrieveDICOMFilesFromPACS *retrieveDICOMFilesFromPACS;
        QString fileName;
    };

    struct MoveSCPCallbackData
    {
        T_ASC_Association *association;
        T_ASC_PresentationContextID presentationContextId;
        RetrieveDICOMFilesFromPACS *retrieveDICOMFilesFromPACS;
    };

    
    PacsDevice m_pacs;
    PACSConnection *m_pacsConnection;

    int m_numberOfImagesRetrieved;

    bool m_abortIsRequested;

};

};
#endif
