
#ifndef DVIEWRISREQUESTMANAGER_H
#define DVIEWRISREQUESTMANAGER_H

#include <QQueue>
#include <QHash>
#include <QStringList>
#include <QQueue>

#include "listenrisrequests.h"
#include "pacsdevice.h"
#include "pacsjob.h"

class QThread;

namespace dview {

class DicomMask;
class Patient;
class Study;
class QPopUpRISRequestsScreen;
class QueryPacsJob;
class RetrieveDICOMFilesFromPACSJob;

 
                                                                         
   
class RISRequestManager : public QObject {
Q_OBJECT
public:
    RISRequestManager();
    
    ~RISRequestManager();

    
    void listen();

public slots:
    
    void processRISRequest(DicomMask mask);

signals:
    
    void listenRISRequests();

    
    void stopListenRISRequests();

    
    void viewStudyRetrievedFromRISRequest(QString studyInstanceUID);

    
    void loadStudyRetrievedFromRISRequest(QString studyInstanceUID);

private slots:

    
    void queryPACSJobFinished(PACSJobPointer pacsJob);

    
    void queryPACSJobCancelled(PACSJobPointer pacsJob);

    
    void retrieveDICOMFilesFromPACSJobCancelled(PACSJobPointer pacsJob);

    
    void retrieveDICOMFilesFromPACSJobFinished(PACSJobPointer pacsJob);

    
    void showListenRISRequestsError(ListenRISRequests::ListenRISRequestsError error);

private:
    enum DICOMSourcesFromRetrieveStudy { PACS = 0, Database = 1 };

    
    
    void initialize();

    
    void createConnections();

    
    void queryPACSRISStudyRequest(DicomMask mask);

    
    
    void enqueueQueryPACSJobToPACSManagerAndConnectSignals(PACSJobPointer queryPacsJob);

    
    void queryRequestRISFinished();

    
    void errorQueryingStudy(PACSJobPointer queryPACSJob);

    
    void addFoundStudiesToRetrieveQueue(PACSJobPointer queryPACSJob);

    
    void retrieveFoundStudiesInQueue();

    
    
    void retrieveStudyFoundInQueryPACS(Study *study);

    
    PACSJobPointer retrieveStudyFromPACS(Study *study);

    
    void retrieveStudyFromDatabase(Study *study);

    
    void doActionsAfterRetrieve(Study *study);

    
    
    
    
    
    DICOMSourcesFromRetrieveStudy getDICOMSouceFromRetrieveStudy(Study *study);

    
    bool askToUserIfRetrieveFromPACSStudyWhenExistsInDatabase(const QString &fullPatientName) const;

private:
    
    
    
    
    
    
    
    QQueue<DicomMask> m_queueRISRequests;
    ListenRISRequests *m_listenRISRequests;

    QPopUpRISRequestsScreen *m_qpopUpRISRequestsScreen;

    
    QThread *m_listenRISRequestsQThread;

    
    
    QStringList m_studiesInstancesUIDRequestedToRetrieve;

    
    QHash<int, PACSJobPointer> m_queryPACSJobPendingExecuteOrExecuting;

    int m_numberOfStudiesAddedToRetrieveForCurrentRisRequest;

    
    bool m_hasBeenAskedToUserIfExistingStudiesInDatabaseHaveToBeenRetrievedAgain;
    
    bool m_studiesInDatabaseHaveToBeenRetrievedAgain;

    
    
    
    
    static const int secondsTimeOutToHidePopUpAndAutoCloseQMessageBox;

    QQueue<Study*> m_studiesToRetrieveQueue;

    
    QString m_accessionNumberOfLastRequest;

    
    bool m_signalViewStudyEmittedForLastRISRequest;
};

};  

#endif
