// note: reviewed
﻿#include "pacsmanager.h"

#include "inputoutputsettings.h"
#include "logging.h"

#include <ThreadWeaver/Queue>

namespace dview {

PacsManager::PacsManager()
{
    Settings settings;

    m_queryQueue = NULL;
    m_queryQueue = new ThreadWeaver::Queue();
    m_queryQueue->setMaximumNumberOfThreads(settings.getValue(InputOutputSettings::MaximumPACSConnections).toInt());

    m_sendDICOMFilesToPACSQueue = new ThreadWeaver::Queue();
    m_sendDICOMFilesToPACSQueue->setMaximumNumberOfThreads(settings.getValue(InputOutputSettings::MaximumPACSConnections).toInt());

    m_retrieveDICOMFilesFromPACSQueue = new ThreadWeaver::Queue();
    
    m_retrieveDICOMFilesFromPACSQueue ->setMaximumNumberOfThreads(1);
}

void PacsManager::enqueuePACSJob(PACSJobPointer pacsJob)
{
    pacsJob->setSelfPointer(pacsJob);

    switch (pacsJob->getPACSJobType())
    {
        case PACSJob::SendDICOMFilesToPACSJobType:
            m_sendDICOMFilesToPACSQueue->enqueue(pacsJob);
            break;
        case PACSJob::RetrieveDICOMFilesFromPACSJobType:
            m_retrieveDICOMFilesFromPACSQueue->enqueue(pacsJob);
            break;
        case PACSJob::QueryPACS:
            m_queryQueue->enqueue(pacsJob);
            break;
        default:
            ERROR_LOG("Tipus de job invalid");
            break;
    }

    emit newPACSJobEnqueued(pacsJob);
}


bool PacsManager::isExecutingPACSJob()
{
    return !m_sendDICOMFilesToPACSQueue->isIdle() || !m_retrieveDICOMFilesFromPACSQueue->isIdle() || !m_queryQueue->isIdle();
}

bool PacsManager::isExecutingPACSJob(PACSJob::PACSJobType pacsJobType)
{
    switch (pacsJobType)
    {
        case PACSJob::SendDICOMFilesToPACSJobType:
            return !m_sendDICOMFilesToPACSQueue->isIdle();
            break;
        case PACSJob::RetrieveDICOMFilesFromPACSJobType:
            return !m_retrieveDICOMFilesFromPACSQueue->isIdle();
            break;
        case PACSJob::QueryPACS:
            return !m_queryQueue->isIdle();
            break;
        default:
            ERROR_LOG("Metode isExecutingPACS ha rebut un Tipus de job invalid");
            return false;
    }
}

void PacsManager::requestCancelPACSJob(PACSJobPointer pacsJob)
{
    
    

    bool pacsJobIsExecuting;

    emit requestedCancelPACSJob(pacsJob);

    switch (pacsJob->getPACSJobType())
    {
        case PACSJob::SendDICOMFilesToPACSJobType:
            pacsJobIsExecuting = !m_sendDICOMFilesToPACSQueue->dequeue(pacsJob);
            break;
        case PACSJob::RetrieveDICOMFilesFromPACSJobType:
            pacsJobIsExecuting = !m_retrieveDICOMFilesFromPACSQueue->dequeue(pacsJob);
            break;
        case PACSJob::QueryPACS:
            pacsJobIsExecuting = !m_queryQueue->dequeue(pacsJob);
            break;
        default:
            ERROR_LOG("Metode requestCancel ha rebut un Tipus de job invalid");
            return;
    }

    if (pacsJobIsExecuting)
    {
        
        pacsJob->requestAbort();
    }
}

void PacsManager::requestCancelAllPACSJobs()
{
    m_sendDICOMFilesToPACSQueue->dequeue();
    m_sendDICOMFilesToPACSQueue->requestAbort();
    m_retrieveDICOMFilesFromPACSQueue->dequeue();
    m_retrieveDICOMFilesFromPACSQueue->requestAbort();
    m_queryQueue->dequeue();
    m_queryQueue->requestAbort();
}

void PacsManager::retrieveStudy(void *requester, PacsDevice pacsDevice, RetrieveDICOMFilesFromPACSJob::RetrievePriorityJob priority, Study *study)
{
    PACSJobPointer job(new RetrieveDICOMFilesFromPACSJob(std::move(pacsDevice), priority, study));

    connect(job.data(), &PACSJob::PACSJobStarted, [this, requester](PACSJobPointer pacsJob) {
        emit studyRetrieveStarted(requester, pacsJob);
    });

    connect(job.data(), &PACSJob::PACSJobFinished, [this, requester](PACSJobPointer pacsJob) {
        
        auto retrieveJob = pacsJob.objectCast<RetrieveDICOMFilesFromPACSJob>();
        if (retrieveJob->getStatus() != PACSRequestStatus::RetrieveOk && retrieveJob->getStatus() != PACSRequestStatus::RetrieveSomeDICOMFilesFailed)
        {
            emit studyRetrieveFailed(requester, pacsJob);
            return;
        }
        emit studyRetrieveFinished(requester, pacsJob);
    });

    connect(job.data(), &PACSJob::PACSJobCancelled, [this, requester](PACSJobPointer pacsJob) {
        emit studyRetrieveCancelled(requester, pacsJob);
    });

    enqueuePACSJob(job);
}

}; 
