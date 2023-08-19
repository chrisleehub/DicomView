#ifndef DVIEWRELATEDSTUDIESMANAGER_H
#define DVIEWRELATEDSTUDIESMANAGER_H

#include <QObject>
#include <QHash>
#include <QStringList>
#include <QDate>

#include "pacsdevice.h"
#include "pacsjob.h"

namespace dview {

class Patient;
class Study;
class DicomMask;
class PacsManager;
class QueryPacsJob;

 
                                                                                                                          
                                                                                                                                 
                                                                                     
   
                                                                                                                  
                                                                                                                   
                                                                                                        
                                                  
  
class RelatedStudiesManager : public QObject {
Q_OBJECT
public:
    RelatedStudiesManager();
    ~RelatedStudiesManager();

    
    enum LoadStatus { Loaded, Retrieving, Failed };

    
    
    
    void queryMergedPreviousStudies(Study *study);

    
    
    
    void queryMergedStudies(Patient *patient);

    
    void cancelCurrentQuery();

    
    bool isExecutingQueries();

    
    void retrieveAndLoad(Study *study, const PacsDevice &pacsDevice);

    
    RelatedStudiesManager::LoadStatus loadStudy(Study *study);

    
    QList<Study*> getStudiesFromDatabase(Patient *patient);

signals:
    
    void queryStudiesFinished(QList<Study*>);

    
    void errorQueryingStudies(PacsDevice pacs);

    
    void errorDownloadingStudy(QString studyUID);

    
    void studyRetrieveStarted(QString studyInstanceUid);
    
    void studyRetrieveFinished(QString studyInstanceUid);
    
    void studyRetrieveFailed(QString studyInstanceUid);
    
    void studyRetrieveCancelled(QString studyInstanceUid);

    
    void studyLoaded(Study *study);

private:
    
    
    
    void makeAsynchronousStudiesQuery(Patient *patient, QDate untilDate = QDate());

    
    DicomMask getBasicDicomMask();

    
    
    
    bool isStudyInMergedStudyList(Study *study);

    
    bool isMainStudy(Study *study);

    
    void initializeQuery();

    
    
    void enqueueQueryPACSJobToPACSManagerAndConnectSignals(PACSJobPointer queryPACSJob);

    
    
    void mergeFoundStudiesInQuery(PACSJobPointer queryPACSJob);

    
    void errorQueringPACS(PACSJobPointer queryPACSJob);

    
    void queryFinished();

    
    void deleteQueryResults();

    
    QList<PacsDevice> getPACSRetrievedStudiesOfPatient(Patient *patient);

    
    
    QList<DicomMask> getDicomMasks(Patient *patient);

private slots:
    
    void queryPACSJobFinished(PACSJobPointer pacsJob);

    
    void queryPACSJobCancelled(PACSJobPointer pacsJob);

    
    void onStudyRetrieveStarted(void *requester, PACSJobPointer pacsJob);
    
    void onStudyRetrieveFinished(void *requester, PACSJobPointer pacsJob);
    
    void onStudyRetrieveFailed(void *requester, PACSJobPointer pacsJob);
    
    void onStudyRetrieveCancelled(void *requester, PACSJobPointer pacsJob);

private:
    PacsManager *m_pacsManager;
    QList<Study*> m_mergedStudyList;

    
    QString m_studyInstanceUIDOfStudyToFindRelated;
    
    
    
    
    QStringList m_pacsDeviceIDErrorEmited;
    
    QHash<int, PACSJobPointer> m_queryPACSJobPendingExecuteOrExecuting;
    
    bool m_searchRelatedStudiesByName;
};

}

#endif 
