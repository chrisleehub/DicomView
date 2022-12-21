#ifndef DVIEWPACSMANAGER_H
#define DVIEWPACSMANAGER_H

#include "pacsjob.h"
#include "retrievedicomfilesfrompacsjob.h"
#include "singleton.h"

namespace ThreadWeaver {
class Queue;
}

namespace dview {

 
                                                           
   
class PacsManager : public QObject {
Q_OBJECT
public:
    
    PacsManager();

    
    
    
    
    
    
    
    
    

    
    void enqueuePACSJob(PACSJobPointer pacsJob);

    
    bool isExecutingPACSJob();

    
    bool isExecutingPACSJob(PACSJob::PACSJobType pacsJobType);

    
    
    void requestCancelPACSJob(PACSJobPointer pacsJob);

    
    
    void requestCancelAllPACSJobs();

     
                                                                                                      
                                                                                                                                                                
                                           
                                                                                                                         
                                                               
                                                                                
                                                                                   
      
    void retrieveStudy(void *requester, PacsDevice pacsDevice, RetrieveDICOMFilesFromPACSJob::RetrievePriorityJob priority, Study *study);

signals:
    
    void newPACSJobEnqueued(PACSJobPointer pacsJob);

    
    void requestedCancelPACSJob(PACSJobPointer pacsJob);

    
    void studyRetrieveStarted(void *requester, PACSJobPointer pacsJob);
    
    void studyRetrieveFinished(void *requester, PACSJobPointer pacsJob);
    
    void studyRetrieveFailed(void *requester, PACSJobPointer pacsJob);
    
    void studyRetrieveCancelled(void *requester, PACSJobPointer pacsJob);

private:
    ThreadWeaver::Queue *m_queryQueue;
    ThreadWeaver::Queue *m_sendDICOMFilesToPACSQueue;
    ThreadWeaver::Queue *m_retrieveDICOMFilesFromPACSQueue;
};

typedef Singleton<PacsManager> PacsManagerSingleton;

}

#endif
