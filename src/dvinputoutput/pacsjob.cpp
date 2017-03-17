#include "pacsjob.h"

namespace dview {

namespace {

int PACSJobPointerMetaTypeId = qRegisterMetaType<PACSJobPointer>("PACSJobPointer");

}

QAtomicInt PACSJob::m_jobIDCounter(0);

PACSJob::PACSJob(PacsDevice pacsDevice)
{
    m_pacsDevice = pacsDevice;
    m_jobID = m_jobIDCounter++;
    m_abortIsRequested = false;
}

PacsDevice PACSJob::getPacsDevice()
{
    return m_pacsDevice;
}

int PACSJob::getPACSJobID()
{
    return m_jobID;
}

void PACSJob::aboutToBeDequeued(ThreadWeaver::QueueAPI *)
{
    
    
    emit PACSJobCancelled(m_selfPointer.toStrongRef());
}

void PACSJob::requestAbort()
{
    m_abortIsRequested = true;
    requestCancelJob();
}

bool PACSJob::isAbortRequested()
{
    return m_abortIsRequested;
}

void PACSJob::setSelfPointer(const PACSJobPointer &self)
{
    m_selfPointer = self;
}

void PACSJob::defaultBegin(const ThreadWeaver::JobPointer &job, ThreadWeaver::Thread *thread)
{
    Q_UNUSED(thread)
    emit PACSJobStarted(job.dynamicCast<PACSJob>());
}

void PACSJob::defaultEnd(const ThreadWeaver::JobPointer &job, ThreadWeaver::Thread *thread)
{
    Q_UNUSED(thread)

    if (!m_abortIsRequested)
    {
        emit PACSJobFinished(job.dynamicCast<PACSJob>());
    }
    else
    {
        emit PACSJobCancelled(job.dynamicCast<PACSJob>());
    }
}

};
