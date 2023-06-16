#ifndef DVIEWPACSJOB_H
#define DVIEWPACSJOB_H

#include <QObject>
#include <ThreadWeaver/Job>
#include <ThreadWeaver/Thread>

#include "pacsdevice.h"

namespace ThreadWeaver {

class WeaverInterface;

}

namespace dview {

class PACSJob;
typedef QSharedPointer<PACSJob> PACSJobPointer;

 
                                                                                                                                                

                                                                                                                                                
                                                    
   
class PACSJob : public QObject, public ThreadWeaver::Job {
Q_OBJECT
public:
    enum PACSJobType { SendDICOMFilesToPACSJobType, RetrieveDICOMFilesFromPACSJobType, QueryPACS };

    
    PACSJob(PacsDevice pacsDevice);

    
    int getPACSJobID();

    
    PacsDevice getPacsDevice();

    
    virtual PACSJob::PACSJobType getPACSJobType() = 0;

    
    
    
    void requestAbort();

    
    bool isAbortRequested();

    
    
    void aboutToBeDequeued(ThreadWeaver::QueueAPI *weaver);

    
    void setSelfPointer(const PACSJobPointer &self);

signals:
    
    void PACSJobStarted(PACSJobPointer);

    
    void PACSJobFinished(PACSJobPointer);

    
    void PACSJobCancelled(PACSJobPointer);

protected:
    virtual void defaultBegin(const ThreadWeaver::JobPointer &job, ThreadWeaver::Thread *thread);
    virtual void defaultEnd(const ThreadWeaver::JobPointer &job, ThreadWeaver::Thread *thread);

protected:
    
    
    
    QWeakPointer<PACSJob> m_selfPointer;

private:
    
    virtual void requestCancelJob() = 0;

private:
    static QAtomicInt m_jobIDCounter;
    int m_jobID;
    PacsDevice m_pacsDevice;
    bool m_abortIsRequested;
};

};

Q_DECLARE_METATYPE(QSharedPointer<dview::PACSJob>)

#endif
